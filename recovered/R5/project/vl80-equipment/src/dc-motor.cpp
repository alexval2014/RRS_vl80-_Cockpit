#include <dc-motor.h>

#include <algorithm>
#include <cmath>

namespace
{
constexpr double PI = 3.14159265358979323846;
}

DCMotor::DCMotor(QObject *parent)
    : Device(parent)
{
}

DCMotor::~DCMotor()
{
}

int DCMotor::detectFieldWeakStage(double beta_cmd) const
{
    // Commands in VL80S are discrete: 0.96 / 0.70 / 0.52 / 0.43.
    if (beta_cmd > 0.83)
        return 0;
    if (beta_cmd > 0.61)
        return 1;
    if (beta_cmd > 0.475)
        return 2;
    return 3;
}

double DCMotor::fieldShuntResistanceForCommand() const
{
    switch (detectFieldWeakStage(beta))
    {
    case 1: return std::max(op1_field_shunt_ohm, 1.0e-6);
    case 2: return std::max(op2_field_shunt_ohm, 1.0e-6);
    case 3: return std::max(op3_field_shunt_ohm, 1.0e-6);
    default: return std::max(permanent_field_shunt_ohm, 1.0e-6);
    }
}

double DCMotor::inductiveShuntL(double shunt_current_a) const
{
    if (detectFieldWeakStage(beta) == 0)
        return 0.0;

    const double current = std::abs(shunt_current_a);
    if (current <= 100.0)
        return ish_inductance_low_current_h;
    if (current >= 520.0)
        return ish_inductance_520a_h;

    const double f = (current - 100.0) / 420.0;
    return ish_inductance_low_current_h +
        (ish_inductance_520a_h - ish_inductance_low_current_h) * f;
}

double DCMotor::magneticFlux(double If) const
{
    const double current = std::min(std::abs(If), flux_curve_current_limit_a);
    const double base_current = std::max(Inom, 1.0);
    const double x = current / base_current;
    const double x_ref = std::max(flux_reference_current_a, 1.0) / base_current;

    double raw = 0.0;
    double raw_ref = 0.0;

    for (size_t i = 0; i < a.size(); ++i)
    {
        raw += a[i] * std::pow(x, static_cast<int>(i + 1));
        raw_ref += a[i] * std::pow(x_ref, static_cast<int>(i + 1));
    }

    if (std::abs(raw_ref) < 1.0e-9)
        return 0.0;

    return std::max(0.0, flux_reference_wb * raw / raw_ref);
}

double DCMotor::cPhi(double If) const
{
    return emf_constant_per_flux * magneticFlux(If);
}

void DCMotor::calcSeriesDerivatives(const state_vector_t &Y,
                                    double &dIa,
                                    double &dIf) const
{
    const double Ia = std::max(0.0, Y[0]);
    const double If = std::max(0.0, Y[1]);

    const double Ra = getAncorResistance() + external_ancor_resistance;
    const double Rf = getFieldResistance();
    const double Rsh = fieldShuntResistanceForCommand();
    const double Ish = Ia - If;
    const double Lsh = inductiveShuntL(Ish);

    const double E =
        static_cast<double>(direction) * omega * cPhi(If);

    // Equivalent two-current circuit:
    //   Ua = Ra*Ia + La*dIa + E + (Rf*If + Lf*dIf)
    //   Rf*If + Lf*dIf = Rsh*(Ia-If) + Lsh*(dIa-dIf)
    // This retains a separate field-current state and the ISh-95 transient
    // effect while remaining compatible with the existing two-state Device.
    const double rhs1 = Ua - E - Ra * Ia - Rf * If -
        brushVoltageDropForCurrent(Ia);
    const double rhs2 = Rsh * Ia - (Rsh + Rf) * If;

    const double A = std::max(La, 1.0e-7);
    const double B = std::max(Lf, 1.0e-7);
    const double C = -Lsh;
    const double D = B + Lsh;
    const double det = A * D - B * C;

    if (std::abs(det) < 1.0e-12)
    {
        dIa = 0.0;
        dIf = 0.0;
        return;
    }

    dIa = (rhs1 * D - B * rhs2) / det;
    dIf = (A * rhs2 - C * rhs1) / det;
}

void DCMotor::preStep(state_vector_t &Y, double t)
{
    (void)t;

    if (external_field_current_enabled)
    {
        Y[1] = external_field_current;
    }
    else if (field_mode == SERIES)
    {
        if (Y[0] < 0.0)
            Y[0] = 0.0;
        if (Y[1] < 0.0)
            Y[1] = 0.0;
    }

    if (field_mode == SERIES)
    {
        calcSeriesDerivatives(Y, dIa_dt_diag, dIf_dt_diag);
    }
    else
    {
        // Diagnostics for braking/independent field mode.
        const double Ra = getAncorResistance() + external_ancor_resistance;
        const double Rf = getFieldResistance();
        const double E = static_cast<double>(direction) * omega * cPhi(Y[1]);

        dIa_dt_diag =
            (Ua - Ra * Y[0] - E - brushVoltageDropForCurrent(Y[0])) /
            std::max(La, 1.0e-7);

        if (external_field_current_enabled)
            dIf_dt_diag = 0.0;
        else if (field_mode == INDEPENDENT)
            dIf_dt_diag =
                (Uf - Rf * Y[1]) /
                std::max(Lf, 1.0e-7);
        else
            dIf_dt_diag = 0.0;
    }

    const double Ia = Y[0];
    const double If = Y[1];

    magnetic_flux_wb = magneticFlux(If);
    back_emf_v =
        static_cast<double>(direction) *
        omega * emf_constant_per_flux * magnetic_flux_wb;

    M =
        static_cast<double>(direction) *
        torque_calibration *
        Ia * emf_constant_per_flux * magnetic_flux_wb;

    field_shunt_current_a =
        (field_mode == SERIES)
        ? std::max(0.0, Ia - If)
        : 0.0;

    field_beta_actual =
        (field_mode == SERIES && std::abs(Ia) > 1.0)
        ? std::clamp(If / Ia, 0.0, 1.20)
        : ((field_mode == SERIES) ? 0.0 : 1.0);

    field_weak_stage =
        (field_mode == SERIES)
        ? detectFieldWeakStage(beta)
        : 0;

    field_shunt_resistance_ohm =
        (field_mode == SERIES)
        ? fieldShuntResistanceForCommand()
        : 1.0e9;

    field_shunt_inductance_h =
        (field_mode == SERIES)
        ? inductiveShuntL(field_shunt_current_a)
        : 0.0;

    field_transition_active =
        field_mode == SERIES &&
        std::abs(field_beta_actual - beta) > 0.035 &&
        std::abs(Ia) > 50.0;

    const double current_for_linear_flux = std::max(std::abs(If), 1.0);
    const double linear_flux =
        flux_reference_wb * current_for_linear_flux /
        std::max(flux_reference_current_a, 1.0);

    saturation_ratio =
        std::clamp(magnetic_flux_wb / std::max(linear_flux, 1.0e-9),
                   0.0,
                   1.5);

    const double abs_rpm = std::abs(getSpeedRPM());
    const double speed_ratio =
        abs_rpm / std::max(nominal_speed_rpm, 1.0);
    const double flux_ratio =
        magnetic_flux_wb / std::max(flux_reference_wb, 1.0e-6);
    const double current_ratio =
        std::abs(Ia) / std::max(Inom, 1.0);

    // SOURCE gives about 7.8 kW magnetic loss at rated state. The split
    // between hysteresis-like (f) and eddy-like (f^2) terms is a MODEL.
    const double magnetic_frequency_factor =
        0.60 * std::max(0.15, speed_ratio) +
        0.40 * speed_ratio * speed_ratio;

    magnetic_loss_w =
        magnetic_loss_nominal_w *
        magnetic_frequency_factor *
        flux_ratio * flux_ratio;

    // Residual nominal loss after source-backed hot copper loss and 7.8-kW
    // magnetic loss are removed from the continuous-rating efficiency balance.
    mechanical_stray_loss_w =
        mechanical_stray_loss_nominal_w *
        (0.65 * speed_ratio * speed_ratio +
         0.35 * current_ratio * current_ratio);

    overspeed = abs_rpm > maximum_speed_rpm;

    // Diagnostic commutation/sparking stress. Source material establishes that
    // high current, field weakening, speed and transients worsen commutation,
    // while ISh-95 is installed specifically to mitigate transient current
    // redistribution. The weighting below is MODEL/CALIBRATION and does not
    // actuate protections in 6.10A.
    const double hourly_current_ratio =
        std::abs(Ia) / 880.0;
    const double max_speed_ratio =
        abs_rpm / std::max(maximum_speed_rpm, 1.0);
    const double weakening =
        (field_mode == SERIES)
        ? std::clamp((normal_field_command - field_beta_actual) /
                     std::max(normal_field_command - op3_field_command, 0.01),
                     0.0,
                     1.0)
        : 0.0;
    const double transient =
        std::clamp(
            0.5 * std::abs(dIa_dt_diag) /
                std::max(current_derivative_scale_a_s, 1.0) +
            0.5 * std::abs(dIf_dt_diag) /
                std::max(field_derivative_scale_a_s, 1.0),
            0.0,
            1.0);

    const double ish_credit =
        (field_weak_stage > 0 && field_shunt_inductance_h > 1.0e-6)
        ? 0.10
        : 0.0;

    commutation_risk = std::clamp(
        0.40 * hourly_current_ratio +
        0.20 * max_speed_ratio +
        0.25 * weakening +
        0.25 * transient -
        ish_credit,
        0.0,
        2.0);

    commutation_warning =
        commutation_risk >= commutation_warning_level;

    // Stage 6.10B brush/collector contact state. EG-61 source literature
    // gives about 3 V total brush-contact drop for both polarities. The
    // increase caused by wear, temperature and poor commutation is MODEL.
    const double height_span =
        std::max(brush_new_height_mm - brush_reject_height_mm, 1.0);
    brush_contact_quality = std::clamp(
        (brush_height_mm - brush_reject_height_mm) / height_span,
        0.0, 1.0);

    const double brush_temp_stress = std::max(
        0.0, (brush_temperature_c - 90.0) / 80.0);
    const double commutation_excess = std::max(0.0, commutation_risk - 0.50);
    const double collector_degradation = std::clamp(
        collector_wear_mm / std::max(collector_wear_limit_mm, 1.0e-6),
        0.0, 2.0);

    brush_voltage_drop_v = brush_contact_drop_nominal_v * std::clamp(
        1.0 + 0.30 * (1.0 - brush_contact_quality) +
        0.20 * brush_temp_stress +
        0.30 * commutation_excess +
        0.15 * collector_degradation,
        0.8, 4.0);

    brush_contact_loss_w =
        std::abs(Ia) * brush_voltage_drop_v;

    spark_intensity = std::clamp(
        commutation_risk *
        (0.55 + 0.45 * std::abs(Ia) / std::max(Inom, 1.0)) *
        (0.50 + 0.50 * abs_rpm / std::max(nominal_speed_rpm, 1.0)),
        0.0, 3.0);

    commutation_extra_loss_w =
        commutation_extra_loss_at_risk1_w *
        spark_intensity * spark_intensity;
}

double DCMotor::getCollectorSurfaceSpeedMps() const
{
    return std::abs(omega) * std::max(collector_diameter_m, 0.0) * 0.5;
}

double DCMotor::brushVoltageDropForCurrent(double current_a) const
{
    if (std::abs(current_a) < 1.0e-9)
        return 0.0;
    return (current_a > 0.0 ? 1.0 : -1.0) * brush_voltage_drop_v;
}

void DCMotor::updateBrushAndCollectorWear(double dt)
{
    const double safe_dt = std::max(0.0, dt);
    const double wheel_speed_m_s =
        std::abs(omega) / std::max(gear_ratio_for_wear, 0.1) *
        std::max(wheel_radius_for_wear_m, 0.01);
    const double distance_km = wheel_speed_m_s * safe_dt / 1000.0;
    equivalent_vehicle_distance_km += distance_km;

    const double current_over = std::max(
        0.0, std::abs(getAncorCurrent()) / std::max(Inom, 1.0) - 1.0);
    const double comm_over = std::max(0.0, commutation_risk - 0.50);
    const double temp_over = std::max(0.0, (brush_temperature_c - 90.0) / 80.0);

    brush_wear_multiplier = std::clamp(
        1.0 + 1.20 * current_over * current_over +
        1.50 * comm_over + 0.80 * temp_over +
        0.40 * std::max(0.0, collector_wear_mm /
                              std::max(collector_wear_limit_mm, 1.0e-6) - 0.5),
        0.25, 8.0);

    const double base_wear_mm_per_km =
        brush_wear_mm_per_10000_km / 10000.0;
    const double brush_delta =
        base_wear_mm_per_km * distance_km * brush_wear_multiplier;

    brush_height_mm = std::max(0.0, brush_height_mm - brush_delta);
    collector_wear_mm +=
        brush_delta * collector_wear_per_brush_wear *
        (1.0 + 0.75 * spark_intensity);
}

void DCMotor::updateDetailedThermalStateFlags()
{
    const double hottest = std::max({
        armature_temperature_c, field_temperature_c,
        commutation_temperature_c, collector_temperature_c,
        brush_temperature_c});

    detailed_thermal_warning =
        hottest >= thermal_warning_temperature_c ||
        isBrushServiceWarning() || isCollectorWearWarning();
    detailed_thermal_critical =
        hottest >= thermal_critical_temperature_c || isBrushReject();
    detailed_cooling_missing =
        cooling_airflow_m3_min < 0.50 * nominal_motor_airflow_m3_min &&
        getInternalLossPower() > 5000.0;

    if (hottest <= thermal_warning_temperature_c)
        detailed_thermal_health = 1.0;
    else if (hottest >= thermal_critical_temperature_c)
        detailed_thermal_health = 0.0;
    else
        detailed_thermal_health =
            1.0 - (hottest - thermal_warning_temperature_c) /
            std::max(thermal_critical_temperature_c -
                     thermal_warning_temperature_c, 1.0);

    if (isBrushServiceWarning())
        detailed_thermal_health = std::min(detailed_thermal_health, 0.60);
    if (isBrushReject() || collector_wear_mm >= 1.5 * collector_wear_limit_mm)
        detailed_thermal_health = 0.0;

    detailed_thermal_health = std::clamp(detailed_thermal_health, 0.0, 1.0);
}

void DCMotor::stepDetailedThermal(double dt,
                                  double ambient_temperature_c,
                                  double airflow_m3_min)
{
    const double total_dt = std::max(0.0, dt);
    thermal_ambient_temperature_c = ambient_temperature_c;
    cooling_airflow_m3_min = std::max(0.0, airflow_m3_min);
    const double airflow_factor = std::clamp(
        cooling_airflow_m3_min / std::max(nominal_motor_airflow_m3_min, 1.0),
        0.0, 1.5);
    cooling_static_pressure_mm_h2o =
        nominal_static_pressure_mm_h2o * airflow_factor * airflow_factor;

    const int steps = std::max(
        1, static_cast<int>(std::ceil(total_dt /
        std::max(thermal_substep_max_s, 0.01))));
    const double h = (steps > 0) ? total_dt / steps : 0.0;

    for (int step_idx = 0; step_idx < steps; ++step_idx)
    {
        const double p_arm = getArmatureCopperLossPower() +
            0.75 * magnetic_loss_w + 0.70 * mechanical_stray_loss_w;
        const double p_field = getFieldCopperLossPower() +
            0.20 * magnetic_loss_w;
        const double p_comm = getCommutationCopperLossPower() +
            0.05 * magnetic_loss_w;
        const double p_collector = 0.45 * brush_contact_loss_w +
            0.30 * mechanical_stray_loss_w +
            0.50 * commutation_extra_loss_w;
        const double p_brush = 0.55 * brush_contact_loss_w +
            0.50 * commutation_extra_loss_w;

        const double qa = (armature_natural_ua_w_k +
                           armature_forced_ua_w_k * airflow_factor) *
                          (armature_temperature_c - thermal_ambient_temperature_c);
        const double qf = (field_natural_ua_w_k +
                           field_forced_ua_w_k * airflow_factor) *
                          (field_temperature_c - thermal_ambient_temperature_c);
        const double qc = (commutation_natural_ua_w_k +
                           commutation_forced_ua_w_k * airflow_factor) *
                          (commutation_temperature_c - thermal_ambient_temperature_c);
        const double qcol = (collector_natural_ua_w_k +
                             collector_forced_ua_w_k * airflow_factor) *
                            (collector_temperature_c - thermal_ambient_temperature_c);
        const double qb = (brush_natural_ua_w_k +
                           brush_forced_ua_w_k * airflow_factor) *
                          (brush_temperature_c - thermal_ambient_temperature_c);

        const double q_ac = ua_armature_commutation_w_k *
            (armature_temperature_c - commutation_temperature_c);
        const double q_ak = ua_armature_collector_w_k *
            (armature_temperature_c - collector_temperature_c);
        const double q_fc = ua_field_commutation_w_k *
            (field_temperature_c - commutation_temperature_c);
        const double q_kb = ua_collector_brush_w_k *
            (collector_temperature_c - brush_temperature_c);

        armature_temperature_c += h / std::max(armature_heat_capacity_j_k, 1.0) *
            (p_arm - qa - q_ac - q_ak);
        field_temperature_c += h / std::max(field_heat_capacity_j_k, 1.0) *
            (p_field - qf - q_fc);
        commutation_temperature_c += h / std::max(commutation_heat_capacity_j_k, 1.0) *
            (p_comm - qc + q_ac + q_fc);
        collector_temperature_c += h / std::max(collector_heat_capacity_j_k, 1.0) *
            (p_collector - qcol + q_ak - q_kb);
        brush_temperature_c += h / std::max(brush_heat_capacity_j_k, 1.0) *
            (p_brush - qb + q_kb);

        detailed_cooling_power_w = qa + qf + qc + qcol + qb;
    }

    updateBrushAndCollectorWear(total_dt);
    updateDetailedThermalStateFlags();
}

void DCMotor::ode_system(const state_vector_t &Y,
                         state_vector_t &dYdt,
                         double t)
{
    (void)t;

    const double Ra = getAncorResistance();
    const double Rf = getFieldResistance();
    const double Ra_total = Ra + external_ancor_resistance;

    switch (field_mode)
    {
    case SERIES:
        calcSeriesDerivatives(Y, dYdt[0], dYdt[1]);
        break;

    case PARALLEL:
        dYdt[0] =
            (Ua -
             Ra_total * Y[0] -
             static_cast<double>(direction) * omega * cPhi(Y[1]) -
             brushVoltageDropForCurrent(Y[0])) /
            std::max(La, 1.0e-7);

        if (external_field_current_enabled)
            dYdt[1] = 0.0;
        else
            dYdt[1] =
                (Ua - Rf * Y[1]) /
                std::max(Lf, 1.0e-7);
        break;

    case INDEPENDENT:
        dYdt[0] =
            (Ua -
             Ra_total * Y[0] -
             static_cast<double>(direction) * omega * cPhi(Y[1]) -
             brushVoltageDropForCurrent(Y[0])) /
            std::max(La, 1.0e-7);

        if (external_field_current_enabled)
            dYdt[1] = 0.0;
        else
            dYdt[1] =
                (Uf - Rf * Y[1]) /
                std::max(Lf, 1.0e-7);
        break;
    }
}

void DCMotor::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    // Backward-compatible keys.
    cfg.getDouble(sec, "Ra", Ra20);
    cfg.getDouble(sec, "Rf", Rf20);
    cfg.getDouble(sec, "Unom", Unom);
    cfg.getDouble(sec, "Inom", Inom);

    // Stage 6.10A explicit physical parameters.
    cfg.getDouble(sec, "ArmatureCircuitResistance20", Ra20);
    cfg.getDouble(sec, "ArmatureWindingResistance20", armature_winding_r20);
    cfg.getDouble(sec, "CommutationCompResistance20", commutation_comp_r20);
    Ra20 = armature_winding_r20 + commutation_comp_r20;
    cfg.getDouble(sec, "MainFieldResistance20", Rf20);
    cfg.getDouble(sec, "ArmatureInductanceH", La);
    cfg.getDouble(sec, "FieldInductanceH", Lf);

    cfg.getDouble(sec, "ResistanceReferenceTemperatureC",
                  resistance_reference_temperature_c);
    cfg.getDouble(sec, "CopperTemperatureCoeff",
                  copper_temperature_coeff);

    cfg.getDouble(sec, "EMFConstantPerFlux", emf_constant_per_flux);
    cfg.getDouble(sec, "FluxReferenceCurrentA", flux_reference_current_a);
    cfg.getDouble(sec, "FluxReferenceWb", flux_reference_wb);
    cfg.getDouble(sec, "FluxCurveCurrentLimitA", flux_curve_current_limit_a);
    cfg.getDouble(sec, "TorqueCalibration", torque_calibration);

    cfg.getDouble(sec, "NormalFieldCommand", normal_field_command);
    cfg.getDouble(sec, "OP1FieldCommand", op1_field_command);
    cfg.getDouble(sec, "OP2FieldCommand", op2_field_command);
    cfg.getDouble(sec, "OP3FieldCommand", op3_field_command);

    cfg.getDouble(sec, "PermanentFieldShuntOhm", permanent_field_shunt_ohm);
    cfg.getDouble(sec, "OP1EquivalentFieldShuntOhm", op1_field_shunt_ohm);
    cfg.getDouble(sec, "OP2EquivalentFieldShuntOhm", op2_field_shunt_ohm);
    cfg.getDouble(sec, "OP3EquivalentFieldShuntOhm", op3_field_shunt_ohm);

    cfg.getDouble(sec, "IShInductanceLowCurrentH", ish_inductance_low_current_h);
    cfg.getDouble(sec, "IShInductance520AH", ish_inductance_520a_h);

    cfg.getDouble(sec, "MaximumSpeedRPM", maximum_speed_rpm);
    cfg.getDouble(sec, "NominalSpeedRPM", nominal_speed_rpm);
    cfg.getDouble(sec, "MagneticLossNominalW", magnetic_loss_nominal_w);
    cfg.getDouble(sec, "MechanicalStrayLossNominalW",
                  mechanical_stray_loss_nominal_w);

    cfg.getDouble(sec, "CommutationWarningLevel", commutation_warning_level);
    cfg.getDouble(sec, "CurrentDerivativeScaleAperS",
                  current_derivative_scale_a_s);
    cfg.getDouble(sec, "FieldDerivativeScaleAperS",
                  field_derivative_scale_a_s);

    // Stage 6.10B detailed thermal / brush / collector model.
    cfg.getDouble(sec, "ArmatureHeatCapacityJPerK", armature_heat_capacity_j_k);
    cfg.getDouble(sec, "FieldHeatCapacityJPerK", field_heat_capacity_j_k);
    cfg.getDouble(sec, "CommutationHeatCapacityJPerK", commutation_heat_capacity_j_k);
    cfg.getDouble(sec, "CollectorHeatCapacityJPerK", collector_heat_capacity_j_k);
    cfg.getDouble(sec, "BrushHeatCapacityJPerK", brush_heat_capacity_j_k);
    cfg.getDouble(sec, "ArmatureForcedUAWPerK", armature_forced_ua_w_k);
    cfg.getDouble(sec, "FieldForcedUAWPerK", field_forced_ua_w_k);
    cfg.getDouble(sec, "CommutationForcedUAWPerK", commutation_forced_ua_w_k);
    cfg.getDouble(sec, "CollectorForcedUAWPerK", collector_forced_ua_w_k);
    cfg.getDouble(sec, "BrushForcedUAWPerK", brush_forced_ua_w_k);
    cfg.getDouble(sec, "NominalMotorAirflowM3Min", nominal_motor_airflow_m3_min);
    cfg.getDouble(sec, "NominalStaticPressureMmH2O", nominal_static_pressure_mm_h2o);
    cfg.getDouble(sec, "ThermalWarningTemperatureC", thermal_warning_temperature_c);
    cfg.getDouble(sec, "ThermalCriticalTemperatureC", thermal_critical_temperature_c);
    cfg.getDouble(sec, "ThermalSubstepMaxS", thermal_substep_max_s);

    cfg.getDouble(sec, "BrushNewHeightMm", brush_new_height_mm);
    cfg.getDouble(sec, "BrushServiceHeightMm", brush_service_height_mm);
    cfg.getDouble(sec, "BrushRejectHeightMm", brush_reject_height_mm);
    cfg.getDouble(sec, "BrushPressureN", brush_pressure_n);
    cfg.getDouble(sec, "CollectorDiameterM", collector_diameter_m);
    cfg.getDouble(sec, "CollectorWearLimitMm", collector_wear_limit_mm);
    cfg.getDouble(sec, "BrushContactDropNominalV", brush_contact_drop_nominal_v);
    cfg.getDouble(sec, "BrushWearMmPer10000Km", brush_wear_mm_per_10000_km);
    cfg.getDouble(sec, "CollectorWearPerBrushWear", collector_wear_per_brush_wear);
    cfg.getDouble(sec, "GearRatioForWear", gear_ratio_for_wear);
    cfg.getDouble(sec, "WheelRadiusForWearM", wheel_radius_for_wear_m);
    cfg.getDouble(sec, "CommutationExtraLossAtRisk1W",
                  commutation_extra_loss_at_risk1_w);

    brush_height_mm = brush_new_height_mm;

    int mode = 0;
    cfg.getInt(sec, "FieldMode", mode);
    setFieldMode(static_cast<FieldMode>(mode));
}
