#include "vl80-brake-interaction.h"

#include <physics.h>

#include <algorithm>

VL80BrakeInteraction::VL80BrakeInteraction(QObject *parent)
    : Device(parent)
{
}

void VL80BrakeInteraction::updatePressureSwitches()
{
    // ВУП1. При падении ТМ ниже уставки цепь РТ разбирается.
    if (vup1_closed)
    {
        if (bp_pressure <= vup1_trip_pressure)
            vup1_closed = false;
    }
    else
    {
        if (bp_pressure >= vup1_reset_pressure)
            vup1_closed = true;
    }

    // ВУП2. При подтормаживании КВТ РТ допускается только
    // до 1.3–1.5 кгс/см² в ТЦ. Повторное разрешение — ниже 0.5.
    if (vup2_closed)
    {
        if (bc_pressure >= vup2_trip_pressure)
            vup2_closed = false;
    }
    else
    {
        if (bc_pressure <= vup2_reset_pressure)
            vup2_closed = true;
    }
}

void VL80BrakeInteraction::updateSubstitutionLatch()
{
    // Электрический срыв РТ при тормозной команде требует
    // автоматического пневматического замещения.
    if (rheostatic_requested &&
        electrical_substitution_request)
    {
        substitution_latched = true;
        recovery_armed = false;
    }

    // При экстренном / автостопном торможении включаем местное
    // пневматическое торможение независимо от БУРТ.
    if (emergency_request)
    {
        substitution_latched = true;
        recovery_armed = false;
    }

    // Для исключения автоколебаний "РТ -> замещение -> РТ"
    // после срыва машинист должен снять тормозную команду.
    if (substitution_latched &&
        brake_command_zero &&
        !electrical_substitution_request &&
        !emergency_request)
    {
        recovery_armed = true;
    }

    // После снятия команды ждём реального отпуска ТЦ ниже
    // уставки возврата ВУП2 и восстановления ТМ.
    if (substitution_latched &&
        recovery_armed &&
        vup1_closed &&
        vup2_closed &&
        brake_command_zero)
    {
        substitution_latched = false;
        recovery_armed = false;
    }
}

void VL80BrakeInteraction::updateLogic()
{
    disable_reason_mask = DISABLE_NONE;

    if (!vup1_closed)
        disable_reason_mask |= DISABLE_VUP1_BP;

    if (!vup2_closed)
        disable_reason_mask |= DISABLE_VUP2_BC;

    if (electrical_substitution_request)
        disable_reason_mask |= DISABLE_ELECTRICAL;

    if (emergency_request)
        disable_reason_mask |= DISABLE_EMERGENCY;

    if (substitution_latched)
        disable_reason_mask |= DISABLE_SUBSTITUTION;

    keb_energized =
        rheostatic_requested &&
        rheostatic_active &&
        vup1_closed &&
        vup2_closed &&
        !electrical_substitution_request &&
        !emergency_request &&
        !substitution_latched;

    epv1_energized =
        substitution_latched;
}

void VL80BrakeInteraction::evaluate()
{
    updatePressureSwitches();
    updateSubstitutionLatch();
    updateLogic();
}

double VL80BrakeInteraction::calculateImpulseLineFlow(double p_il,
                                                      double p_fl)
{
    last_fill_flow = 0.0;
    last_vent_flow = 0.0;

    // КЭБ при исправном РТ сообщает импульсную магистраль
    // с атмосферой и не даёт ВР затормозить локомотив.
    if (keb_energized)
    {
        last_vent_flow =
            -keb_vent_coeff *
            pf(std::max(0.0, p_il));

        return last_vent_flow;
    }

    // ЭПВ1 через переключательный клапан 3ПК питает ИМ
    // до давления 1.5–1.8 кгс/см².
    if (epv1_energized &&
        p_fl > p_il &&
        p_il < substitution_target_pressure)
    {
        const double dp =
            std::min(
                p_fl,
                substitution_target_pressure) -
            p_il;

        if (dp > 0.0)
        {
            last_fill_flow =
                substitution_fill_coeff *
                pf(dp);
        }
    }

    return last_fill_flow;
}

void VL80BrakeInteraction::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;
}

void VL80BrakeInteraction::ode_system(const state_vector_t &Y,
                                      state_vector_t &dYdt,
                                      double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80BrakeInteraction::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec,
                  "VUP1TripPressure",
                  vup1_trip_pressure);

    cfg.getDouble(sec,
                  "VUP1ResetPressure",
                  vup1_reset_pressure);

    cfg.getDouble(sec,
                  "VUP2TripPressure",
                  vup2_trip_pressure);

    cfg.getDouble(sec,
                  "VUP2ResetPressure",
                  vup2_reset_pressure);

    cfg.getDouble(sec,
                  "SubstitutionTargetPressure",
                  substitution_target_pressure);

    cfg.getDouble(sec,
                  "SubstitutionFillCoeff",
                  substitution_fill_coeff);

    cfg.getDouble(sec,
                  "KEBVentCoeff",
                  keb_vent_coeff);
}
