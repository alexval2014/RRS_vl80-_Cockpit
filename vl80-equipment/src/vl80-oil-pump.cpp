#include "vl80-oil-pump.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr double PI = 3.14159265358979323846;
constexpr double SQRT3 = 1.7320508075688772935;
constexpr double G = 9.80665;

static double logInterp(double x,
                        double x1,
                        double y1,
                        double x2,
                        double y2)
{
    const double f = std::clamp((x - x1) / (x2 - x1), 0.0, 1.0);
    return std::exp(std::log(y1) + (std::log(y2) - std::log(y1)) * f);
}
}

VL80OilPump::VL80OilPump(QObject *parent)
    : Device(parent)
{
}

double VL80OilPump::rpmToOmega(double rpm)
{
    return rpm * 2.0 * PI / 60.0;
}

double VL80OilPump::omegaToRPM(double omega)
{
    return omega * 60.0 / (2.0 * PI);
}

double VL80OilPump::getSpeedRPM() const
{
    return omegaToRPM(getY(0));
}

sound_state_t VL80OilPump::getSoundState(size_t idx) const
{
    (void)idx;
    return sound_state;
}

float VL80OilPump::getSoundSignal(size_t idx) const
{
    (void)idx;
    return sound_state.createSoundSignal();
}

double VL80OilPump::viscosityCSt(double temperature_c) const
{
    // MODEL fitted to legacy transformer-oil limits used as calibration anchors:
    // ~1600 cSt @ -30 C, ~30 cSt @ +20 C, ~8 cSt @ +50 C.
    // This is not a claim for a specific oil brand; parameters remain XML-tunable.
    if (temperature_c <= 20.0)
        return logInterp(temperature_c, -30.0, 1600.0, 20.0, 30.0);

    return logInterp(temperature_c, 20.0, 30.0, 50.0, 8.0);
}

double VL80OilPump::calculateMotorTorque(double omega,
                                          double voltage) const
{
    if (voltage < U_min || omega_sync <= 0.0)
        return 0.0;

    const double u_ratio = std::clamp(voltage / U_nom, 0.0, 1.25);
    const double s = std::clamp(1.0 - omega / omega_sync, 1.0e-4, 1.0);
    const double s_kr = std::max(critical_slip, 1.0e-4);
    const double mmax = max_torque_nm * u_ratio * u_ratio;

    return 2.0 * mmax / (s / s_kr + s_kr / s);
}

double VL80OilPump::calculatePumpTorque(double omega,
                                         double temperature_c) const
{
    (void)temperature_c;
    if (omega_nom <= 0.0)
        return 0.0;

    const double speed_ratio = std::max(0.0, omega / omega_nom);
    return nominal_torque_nm * speed_ratio * speed_ratio *
           viscosity_torque_factor;
}

double VL80OilPump::calculateCurrent(double omega,
                                      double voltage) const
{
    if (voltage < U_min)
        return 0.0;

    const double u_ratio = std::clamp(voltage / U_nom, 0.0, 1.25);
    const double s = std::clamp(1.0 - omega / omega_sync, 1.0e-4, 1.0);
    const double rotor_component =
        nominal_active_current_a *
        std::pow(s / std::max(nominal_slip, 1.0e-4), slip_current_exponent) *
        u_ratio;

    const double magnetizing = nominal_reactive_current_a * u_ratio;
    const double current = std::sqrt(
        magnetizing * magnetizing + rotor_component * rotor_component);

    return std::min(current, locked_rotor_current_a * u_ratio);
}

void VL80OilPump::preStep(state_vector_t &Y, double t)
{
    (void)t;

    if (!thermal_initialized)
    {
        // Stage 6.2 had Order=1. Stage 6.9D raises it to 2 and initializes
        // the new immersed-motor thermal state from actual oil temperature.
        Y[1] = oil_temperature_c;
        thermal_initialized = true;
    }

    omega_sync = rpmToOmega(rpm_sync);
    omega_nom = rpmToOmega(rpm_nom);

    nominal_slip = std::clamp(
        1.0 - omega_nom / std::max(omega_sync, 1.0e-6),
        1.0e-3,
        0.50);

    nominal_torque_nm =
        shaft_power_nom_w / std::max(omega_nom, 1.0);

    max_torque_nm =
        torque_overload_factor * nominal_torque_nm;

    const double lambda = std::max(torque_overload_factor, 1.01);
    const double x = lambda - std::sqrt(lambda * lambda - 1.0);
    critical_slip = nominal_slip / std::max(x, 1.0e-3);

    const double nominal_input_w =
        shaft_power_nom_w / std::max(efficiency_nom, 0.10);

    nominal_active_current_a =
        nominal_input_w / (SQRT3 * U_nom);

    nominal_reactive_current_a = std::sqrt(std::max(
        0.0,
        current_nom_a * current_nom_a -
        nominal_active_current_a * nominal_active_current_a));

    power_factor_nom = std::clamp(
        nominal_input_w / (SQRT3 * U_nom * current_nom_a),
        0.10,
        0.98);

    const double lock_rotor_component = std::sqrt(std::max(
        1.0e-6,
        locked_rotor_current_a * locked_rotor_current_a -
        nominal_reactive_current_a * nominal_reactive_current_a));

    slip_current_exponent = std::clamp(
        std::log(lock_rotor_component / std::max(nominal_active_current_a, 0.1)) /
        std::log(1.0 / nominal_slip),
        0.20,
        1.50);

    is_powered =
        U_power >= U_min &&
        U_power <= 1.25 * U_max;

    const double omega = std::max(0.0, Y[0]);
    const double speed_ratio =
        (omega_nom > 0.0)
        ? std::clamp(omega / omega_nom, 0.0, 1.25)
        : 0.0;

    slip = std::clamp(
        1.0 - omega / std::max(omega_sync, 1.0e-6),
        0.0,
        1.0);

    oil_viscosity_cst = viscosityCSt(oil_temperature_c);
    viscosity_torque_factor = std::max(
        1.0,
        std::pow(
            std::max(oil_viscosity_cst, 0.1) /
            std::max(viscosity_reference_cst, 0.1),
            viscosity_torque_exponent));

    viscosity_flow_factor = 1.0 /
        (1.0 + viscosity_flow_sensitivity *
               (viscosity_torque_factor - 1.0));

    motor_torque_nm = calculateMotorTorque(omega, U_power);
    pump_load_torque_nm = calculatePumpTorque(omega, oil_temperature_c);
    current_a = calculateCurrent(omega, U_power);

    flow_m3h =
        flow_nom_m3h * speed_ratio * viscosity_flow_factor;

    head_m =
        head_nom_m * speed_ratio * speed_ratio * viscosity_flow_factor;

    hydraulic_power_w =
        oil_density_kgm3 * G *
        (flow_m3h / 3600.0) *
        head_m;

    const double speed_for_pf = std::clamp(speed_ratio, 0.0, 1.0);
    power_factor = is_powered
        ? std::clamp(
            power_factor_start +
            (power_factor_nom - power_factor_start) * speed_for_pf,
            0.10,
            0.98)
        : 0.0;

    apparent_power_va =
        SQRT3 * std::max(U_power, 0.0) * current_a;

    active_power_w =
        apparent_power_va * power_factor;

    const double winding_temp = Y[1];
    const double r_phase =
        phase_resistance_20_ohm *
        std::max(0.5, 1.0 + copper_alpha * (winding_temp - 20.0));

    stator_copper_loss_w =
        3.0 * current_a * current_a * r_phase;

    const double mechanical_power_w =
        std::max(0.0, motor_torque_nm * omega);

    motor_loss_w = std::max(
        stator_copper_loss_w,
        active_power_w - std::min(active_power_w, mechanical_power_w));

    motor_to_oil_heat_w =
        motor_to_oil_ua_w_per_k *
        (Y[1] - oil_temperature_c);

    overload_ratio =
        current_a / std::max(current_nom_a, 0.1);

    is_ready =
        is_powered &&
        speed_ratio >= ready_speed_ratio &&
        flow_m3h >= ready_flow_ratio * flow_nom_m3h;

    motor_stalled =
        is_powered &&
        speed_ratio < 0.25 &&
        current_a > 2.0 * current_nom_a;

    sound_state.state = omega > 0.20 * omega_nom;
    sound_state.pitch = static_cast<float>(speed_ratio);
}

void VL80OilPump::ode_system(const state_vector_t &Y,
                             state_vector_t &dYdt,
                             double t)
{
    (void)t;

    const double omega = std::max(0.0, Y[0]);
    const double mem = calculateMotorTorque(omega, U_power);
    const double mpump = calculatePumpTorque(omega, oil_temperature_c);
    const double mfric = bearing_friction_nms * omega;

    dYdt[0] =
        (mem - mpump - mfric) /
        std::max(rotor_inertia_kgm2, 1.0e-4);

    // Immersed motor: losses heat the winding; circulating oil removes heat.
    dYdt[1] =
        (motor_loss_w - motor_to_oil_heat_w) /
        std::max(motor_thermal_capacity_j_per_k, 1000.0);
}

void VL80OilPump::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec, "U_nom", U_nom);
    cfg.getDouble(sec, "U_min", U_min);
    cfg.getDouble(sec, "U_max", U_max);
    cfg.getDouble(sec, "rpm_sync", rpm_sync);
    cfg.getDouble(sec, "rpm_nom", rpm_nom);
    cfg.getDouble(sec, "shaft_power_nom_w", shaft_power_nom_w);
    cfg.getDouble(sec, "current_nom_a", current_nom_a);
    cfg.getDouble(sec, "efficiency_nom", efficiency_nom);
    cfg.getDouble(sec, "phase_resistance_20_ohm", phase_resistance_20_ohm);
    cfg.getDouble(sec, "copper_alpha", copper_alpha);

    cfg.getDouble(sec, "locked_rotor_current_a", locked_rotor_current_a);
    cfg.getDouble(sec, "torque_overload_factor", torque_overload_factor);
    cfg.getDouble(sec, "rotor_inertia_kgm2", rotor_inertia_kgm2);
    cfg.getDouble(sec, "bearing_friction_nms", bearing_friction_nms);

    cfg.getDouble(sec, "flow_nom_m3h", flow_nom_m3h);
    cfg.getDouble(sec, "head_nom_m", head_nom_m);
    cfg.getDouble(sec, "oil_density_kgm3", oil_density_kgm3);
    cfg.getDouble(sec, "viscosity_torque_exponent", viscosity_torque_exponent);
    cfg.getDouble(sec, "viscosity_flow_sensitivity", viscosity_flow_sensitivity);
    cfg.getDouble(sec, "viscosity_reference_cst", viscosity_reference_cst);

    cfg.getDouble(sec, "oil_temp_min_c", oil_temp_min_c);
    cfg.getDouble(sec, "oil_temp_max_c", oil_temp_max_c);
    cfg.getDouble(sec, "cold_start_forbidden_c", cold_start_forbidden_c);

    cfg.getDouble(sec, "ready_speed_ratio", ready_speed_ratio);
    cfg.getDouble(sec, "ready_flow_ratio", ready_flow_ratio);
    cfg.getDouble(sec, "motor_thermal_capacity_j_per_k", motor_thermal_capacity_j_per_k);
    cfg.getDouble(sec, "motor_to_oil_ua_w_per_k", motor_to_oil_ua_w_per_k);
}
