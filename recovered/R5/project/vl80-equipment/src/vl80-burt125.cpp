#include "vl80-burt125.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr double TF_TO_N = 9806.65;
}

VL80BURT125::VL80BURT125(QObject *parent)
    : Device(parent)
{
}

void VL80BURT125::setForceSelector(int value)
{
    force_selector = std::clamp(value, 0, 11);
    selected_force_tf = calculateSelectedForceTf();
}

double VL80BURT125::calculateSelectedForceTf() const
{
    // Источники однозначно задают 12 положений и диапазон 20..50 тс.
    // Точные промежуточные калибровки в доступном описании не приведены,
    // поэтому используем линейную интерполяцию по 12 положениям.
    return
        20.0 +
        30.0 *
        static_cast<double>(force_selector) /
        11.0;
}

double VL80BURT125::calculateArmatureLimit() const
{
    if (speed_kmh <= high_speed_begin_kmh)
        return armature_limit_normal;

    if (speed_kmh >= high_speed_full_kmh)
        return armature_limit_high_speed;

    const double k =
        (speed_kmh - high_speed_begin_kmh) /
        (high_speed_full_kmh - high_speed_begin_kmh);

    return
        armature_limit_normal +
        (armature_limit_high_speed -
         armature_limit_normal) * k;
}

void VL80BURT125::resetController()
{
    vuv_control = 0.0;
    requested_force_n = 0.0;
    target_speed_kmh = max_speed_setpoint_kmh;

    force_error_n = 0.0;
    speed_error_kmh = 0.0;
    speed_integral_n = 0.0;

    low_speed_timer = 0.0;
    low_speed_switch_transition = false;
    low_speed_shunt = false;

    armature_limit_active = false;
    field_limit_active = false;
    high_speed_limit_active = false;

    pt_elapsed = 0.0;
    pt_ramp = 0.0;
}

void VL80BURT125::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;
}

void VL80BURT125::stepDiscrete(double t, double dt)
{
    (void)t;

    dt = std::max(0.0, dt);

    selected_force_tf =
        calculateSelectedForceTf();

    armature_current_limit =
        calculateArmatureLimit();

    field_current_limit =
        field_limit;

    high_speed_limit_active =
        speed_kmh >= high_speed_begin_kmh;

    if (!enabled || brake_position <= 0)
    {
        resetController();
        return;
    }

    // Положение П: силовая схема собрана, но БУРТ блокирует
    // управляющие импульсы ВУВ — тока возбуждения нет.
    if (brake_position == 1)
    {
        vuv_control = 0.0;
        requested_force_n = 0.0;
        pt_elapsed = 0.0;
        pt_ramp = 0.0;
        return;
    }

    // ----------------------------------------------------------
    // БРП / контакторы 31-34.
    //
    // При снижении ниже 35 км/ч — выдержка времени перед
    // шунтированием реостатов; при росте выше 40 км/ч
    // возвращаем полное сопротивление.
    // ----------------------------------------------------------
    if (!low_speed_shunt && speed_kmh < low_speed_on_kmh)
    {
        low_speed_switch_transition = true;
        low_speed_timer += dt;

        if (low_speed_timer >= low_speed_delay)
        {
            low_speed_shunt = true;
            low_speed_switch_transition = false;
            low_speed_timer = low_speed_delay;
        }
    }
    else if (low_speed_shunt && speed_kmh > low_speed_off_kmh)
    {
        low_speed_shunt = false;
        low_speed_switch_transition = false;
        low_speed_timer = 0.0;
    }
    else if (!low_speed_shunt)
    {
        low_speed_switch_transition = false;
        low_speed_timer = 0.0;
    }

    // ----------------------------------------------------------
    // Задание тормозной силы.
    // ----------------------------------------------------------
    if (brake_position == 2)
    {
        // ПТ: плавное нарастание до ~12 тс за 1..2 с.
        pt_elapsed += dt;
        pt_ramp =
            std::clamp(
                pt_elapsed /
                std::max(pt_ramp_time, 1.0e-6),
                0.0,
                1.0);

        requested_force_n =
            preliminary_force_tf *
            TF_TO_N *
            pt_ramp;

        target_speed_kmh =
            max_speed_setpoint_kmh;

        speed_integral_n = 0.0;
        speed_error_kmh = 0.0;
    }
    else
    {
        // Сектор Т:
        // начало сектора = максимальная уставка скорости,
        // крайнее положение = 0 км/ч.
        pt_elapsed = 0.0;
        pt_ramp = 0.0;

        target_speed_kmh =
            max_speed_setpoint_kmh *
            (1.0 - brake_t_level);

        speed_error_kmh =
            speed_kmh -
            target_speed_kmh;

        const double force_max_n =
            selected_force_tf *
            TF_TO_N;

        speed_integral_n +=
            speed_ki *
            speed_error_kmh *
            dt;

        speed_integral_n =
            std::clamp(
                speed_integral_n,
                0.0,
                force_max_n);

        requested_force_n =
            std::clamp(
                speed_kp *
                speed_error_kmh +
                speed_integral_n,
                0.0,
                force_max_n);
    }

    // ----------------------------------------------------------
    // Основной канал регулирования тормозной силы.
    // ----------------------------------------------------------
    force_error_n =
        requested_force_n -
        actual_force_n;

    vuv_control +=
        force_control_rate *
        force_error_n *
        dt;

    // Перед переключением R=1 -> 0.54 Ом БУРТ кратковременно
    // уменьшает возбуждение, чтобы не получить бросок Ia.
    if (low_speed_switch_transition)
        vuv_control =
            std::min(
                vuv_control,
                low_speed_derate);

    // ----------------------------------------------------------
    // БОТ — ограничения тока якоря и возбуждения.
    // ----------------------------------------------------------
    armature_limit_active =
        max_armature_current >
        armature_current_limit;

    if (armature_limit_active)
    {
        vuv_control -=
            armature_limit_rate *
            (max_armature_current -
             armature_current_limit) *
            dt;
    }

    field_limit_active =
        field_current >
        field_current_limit;

    if (field_limit_active)
    {
        vuv_control -=
            field_limit_rate *
            (field_current -
             field_current_limit) *
            dt;
    }

    vuv_control =
        std::clamp(
            vuv_control,
            0.0,
            1.0);
}

void VL80BURT125::ode_system(const state_vector_t &Y,
                             state_vector_t &dYdt,
                             double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80BURT125::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec, "MaxSpeedSetpointKmh", max_speed_setpoint_kmh);
    cfg.getDouble(sec, "PreliminaryForceTf", preliminary_force_tf);

    cfg.getDouble(sec, "LowSpeedOnKmh", low_speed_on_kmh);
    cfg.getDouble(sec, "LowSpeedOffKmh", low_speed_off_kmh);
    cfg.getDouble(sec, "LowSpeedDelay", low_speed_delay);
    cfg.getDouble(sec, "LowSpeedDerate", low_speed_derate);

    cfg.getDouble(sec, "ArmatureLimitNormal", armature_limit_normal);
    cfg.getDouble(sec, "ArmatureLimitHighSpeed", armature_limit_high_speed);
    cfg.getDouble(sec, "HighSpeedBeginKmh", high_speed_begin_kmh);
    cfg.getDouble(sec, "HighSpeedFullKmh", high_speed_full_kmh);

    cfg.getDouble(sec, "FieldLimit", field_limit);
    cfg.getDouble(sec, "PTRampTime", pt_ramp_time);

    cfg.getDouble(sec, "SpeedKp", speed_kp);
    cfg.getDouble(sec, "SpeedKi", speed_ki);

    cfg.getDouble(sec, "ForceControlRate", force_control_rate);
    cfg.getDouble(sec, "ArmatureLimitRate", armature_limit_rate);
    cfg.getDouble(sec, "FieldLimitRate", field_limit_rate);
}
