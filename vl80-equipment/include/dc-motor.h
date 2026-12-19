#ifndef     DC_MOTOR_H
#define     DC_MOTOR_H

#include <device.h>
#include <algorithm>
#include <array>
#include <cmath>

/// Generic DC/pulsating-current motor model used by VL80S.
/// Stage 6.10A keeps the public API of the earlier DCMotor but replaces the
/// traction SERIES shortcut If=beta*Ia with a two-current electromagnetic
/// circuit suitable for NB-418K6 field weakening transients.
class DCMotor : public Device
{
public:
    DCMotor(QObject *parent = Q_NULLPTR);
    ~DCMotor();

    enum FieldMode
    {
        SERIES = 0,
        PARALLEL = 1,
        INDEPENDENT = 2
    };

    void setAncorVoltage(double value) { Ua = value; }
    void setFieldVoltage(double value) { Uf = value; }
    void setAncorOmega(double value) { omega = value; }

    /// Commanded excitation ratio. On VL80S this is normally 0.96 / 0.70 /
    /// 0.52 / 0.43. In SERIES mode the actual ratio is now dynamic.
    void setFieldWeak(double value)
    {
        beta = std::clamp(value, 0.0, 1.0);
    }

    double getTorquie() const { return M; } // legacy spelling
    double getTorque() const { return M; }

    void setDirection(int value)
    {
        if (value > 0) direction = 1;
        else if (value < 0) direction = -1;
        else direction = 0;
    }

    void setFieldMode(FieldMode value)
    {
        if (field_mode == value)
            return;

        setY(0, 0.0);
        setY(1, 0.0);
        field_mode = value;
    }

    FieldMode getFieldMode() const { return field_mode; }

    void setExternalAncorResistance(double value)
    {
        external_ancor_resistance = std::max(0.0, value);
    }

    double getExternalAncorResistance() const
    {
        return external_ancor_resistance;
    }

    void setExternalFieldCurrent(double value, bool enable = true)
    {
        external_field_current = std::max(0.0, value);
        external_field_current_enabled = enable;
    }

    void disableExternalFieldCurrent()
    {
        external_field_current_enabled = false;
    }

    // Legacy aggregate thermal API. Stage 6.10B keeps it for compatibility,
    // but detailed resistance feedback is driven by the separated winding nodes.
    void setWindingTemperatureC(double value)
    {
        armature_temperature_c = value;
        field_temperature_c = value;
        commutation_temperature_c = value;
    }

    double getWindingTemperatureC() const
    {
        return std::max({armature_temperature_c, field_temperature_c,
                         commutation_temperature_c});
    }

    /// Stage 6.10B detailed thermal/wear step.
    void stepDetailedThermal(double dt,
                             double ambient_temperature_c,
                             double cooling_airflow_m3_min);

    double getArmatureTemperatureC() const { return armature_temperature_c; }
    double getFieldTemperatureC() const { return field_temperature_c; }
    double getCommutationTemperatureC() const { return commutation_temperature_c; }
    double getCollectorTemperatureC() const { return collector_temperature_c; }
    double getBrushTemperatureC() const { return brush_temperature_c; }
    double getCoolingAirFlowM3Min() const { return cooling_airflow_m3_min; }
    double getCoolingStaticPressureMmH2O() const { return cooling_static_pressure_mm_h2o; }
    double getDetailedCoolingPowerW() const { return detailed_cooling_power_w; }
    double getDetailedThermalHealth() const { return detailed_thermal_health; }
    bool isDetailedThermalWarning() const { return detailed_thermal_warning; }
    bool isDetailedThermalCritical() const { return detailed_thermal_critical; }
    bool isDetailedCoolingMissing() const { return detailed_cooling_missing; }

    double getBrushVoltageDropV() const { return brush_voltage_drop_v; }
    double getBrushContactLossPower() const { return brush_contact_loss_w; }
    double getCommutationExtraLossPower() const { return commutation_extra_loss_w; }
    double getSparkIntensity() const { return spark_intensity; }
    double getBrushHeightMm() const { return brush_height_mm; }
    double getBrushWearMm() const { return std::max(0.0, brush_new_height_mm - brush_height_mm); }
    double getCollectorWearMm() const { return collector_wear_mm; }
    double getBrushWearMultiplier() const { return brush_wear_multiplier; }
    double getBrushContactQuality() const { return brush_contact_quality; }
    double getEquivalentVehicleDistanceKm() const { return equivalent_vehicle_distance_km; }
    double getCollectorSurfaceSpeedMps() const;
    bool isBrushServiceWarning() const { return brush_height_mm <= brush_service_height_mm; }
    bool isBrushReject() const { return brush_height_mm <= brush_reject_height_mm; }
    bool isCollectorWearWarning() const { return collector_wear_mm >= collector_wear_limit_mm; }

    double getAncorCurrent() const { return getY(0); }
    double getFieldCurrent() const { return getY(1); }
    double getFieldShuntCurrent() const { return field_shunt_current_a; }

    double getFieldCoefficientCommand() const { return beta; }
    double getFieldCoefficientActual() const { return field_beta_actual; }
    int getFieldWeakStage() const { return field_weak_stage; }
    bool isFieldTransitionActive() const { return field_transition_active; }

    double getArmatureWindingResistance() const
    {
        return calcCopperResistanceAt(armature_winding_r20, armature_temperature_c);
    }

    double getCommutationCompResistance() const
    {
        return calcCopperResistanceAt(commutation_comp_r20, commutation_temperature_c);
    }

    double getAncorResistance() const
    {
        return getArmatureWindingResistance() + getCommutationCompResistance();
    }

    double getFieldResistance() const
    {
        return calcCopperResistanceAt(Rf20, field_temperature_c);
    }

    double getEquivalentFieldShuntResistanceOhm() const
    {
        return field_shunt_resistance_ohm;
    }

    double getInductiveShuntInductanceH() const
    {
        return field_shunt_inductance_h;
    }

    double getMagneticFluxWb() const { return magnetic_flux_wb; }
    double getBackEMFV() const { return back_emf_v; }
    double getSaturationRatio() const { return saturation_ratio; }

    double getSpeedRPM() const
    {
        return omega * 60.0 / (2.0 * 3.14159265358979323846);
    }

    double getMaximumSpeedRPM() const { return maximum_speed_rpm; }
    bool isOverspeed() const { return overspeed; }

    double getAncorCurrentDerivative() const { return dIa_dt_diag; }
    double getFieldCurrentDerivative() const { return dIf_dt_diag; }

    double getArmatureCopperLossPower() const
    {
        const double Ia = getY(0);
        return Ia * Ia * getArmatureWindingResistance();
    }

    double getCommutationCopperLossPower() const
    {
        const double Ia = getY(0);
        return Ia * Ia * getCommutationCompResistance();
    }

    double getFieldCopperLossPower() const
    {
        const double If = getY(1);
        return If * If * getFieldResistance();
    }

    double getCopperLossPower() const
    {
        return getArmatureCopperLossPower() +
               getCommutationCopperLossPower() +
               getFieldCopperLossPower();
    }

    double getMagneticLossPower() const { return magnetic_loss_w; }
    double getMechanicalStrayLossPower() const { return mechanical_stray_loss_w; }

    double getOtherLossPower() const
    {
        return magnetic_loss_w + mechanical_stray_loss_w +
               brush_contact_loss_w + commutation_extra_loss_w;
    }

    double getInternalLossPower() const
    {
        return getCopperLossPower() + getOtherLossPower();
    }

    double getCommutationRisk() const { return commutation_risk; }
    bool isCommutationWarning() const { return commutation_warning; }

protected:
    double Ua = 0.0;
    double Uf = 0.0;

    /// Ra includes armature + additional poles + compensation winding.
    /// Rf is the main-field winding resistance. Reference: 20 C.
    double Ra20 = 0.0229; // backward-compatible aggregate
    double armature_winding_r20 = 0.0110;
    double commutation_comp_r20 = 0.0119;
    double Rf20 = 0.0079;

    /// Equivalent electrical inductances used by the dynamic current model.
    /// They remain calibration parameters because exact L(I) curves are not
    /// contained in the source set used for this stage.
    double La = 0.00458;
    double Lf = 0.00158;

    double omega = 0.0;
    double Unom = 950.0;
    double Inom = 820.0;
    double beta = 0.96;
    double M = 0.0;
    int direction = 1;

    double external_ancor_resistance = 0.0;
    bool external_field_current_enabled = false;
    double external_field_current = 0.0;

    /// Stage 6.10B separated thermal feedback.
    double armature_temperature_c = 20.0;
    double field_temperature_c = 20.0;
    double commutation_temperature_c = 20.0;
    double collector_temperature_c = 20.0;
    double brush_temperature_c = 20.0;
    double thermal_ambient_temperature_c = 20.0;
    double resistance_reference_temperature_c = 20.0;
    double copper_temperature_coeff = 0.00393;

    // Thermal capacities and heat-transfer coefficients are MODEL/CALIBRATION.
    double armature_heat_capacity_j_k = 650000.0;
    double field_heat_capacity_j_k = 350000.0;
    double commutation_heat_capacity_j_k = 220000.0;
    double collector_heat_capacity_j_k = 120000.0;
    double brush_heat_capacity_j_k = 20000.0;

    double armature_natural_ua_w_k = 18.0;
    double field_natural_ua_w_k = 15.0;
    double commutation_natural_ua_w_k = 12.0;
    double collector_natural_ua_w_k = 10.0;
    double brush_natural_ua_w_k = 7.0;

    double armature_forced_ua_w_k = 140.0;
    double field_forced_ua_w_k = 90.0;
    double commutation_forced_ua_w_k = 85.0;
    double collector_forced_ua_w_k = 70.0;
    double brush_forced_ua_w_k = 35.0;

    double ua_armature_commutation_w_k = 70.0;
    double ua_armature_collector_w_k = 100.0;
    double ua_field_commutation_w_k = 55.0;
    double ua_collector_brush_w_k = 40.0;

    double nominal_motor_airflow_m3_min = 105.0;
    double nominal_static_pressure_mm_h2o = 165.0;
    double cooling_airflow_m3_min = 0.0;
    double cooling_static_pressure_mm_h2o = 0.0;
    double detailed_cooling_power_w = 0.0;
    double detailed_thermal_health = 1.0;
    bool detailed_thermal_warning = false;
    bool detailed_thermal_critical = false;
    bool detailed_cooling_missing = false;
    double thermal_warning_temperature_c = 140.0;
    double thermal_critical_temperature_c = 170.0;
    double thermal_substep_max_s = 0.25;

    // Brush/collector source anchors + wear model.
    int brush_holder_count = 6;
    int brushes_per_holder = 3;
    double brush_new_height_mm = 57.0;
    double brush_service_height_mm = 23.0;
    double brush_reject_height_mm = 20.0;
    double brush_pressure_n = 14.7;
    double collector_diameter_m = 0.520;
    double collector_wear_limit_mm = 0.20;
    double brush_contact_drop_nominal_v = 3.0;
    double brush_height_mm = 57.0;
    double collector_wear_mm = 0.0;
    double brush_wear_mm_per_10000_km = 3.0;
    double collector_wear_per_brush_wear = 0.005;
    double gear_ratio_for_wear = 4.19;
    double wheel_radius_for_wear_m = 0.625;
    double equivalent_vehicle_distance_km = 0.0;
    double brush_wear_multiplier = 1.0;
    double brush_contact_quality = 1.0;
    double brush_voltage_drop_v = 3.0;
    double brush_contact_loss_w = 0.0;
    double commutation_extra_loss_w = 0.0;
    double commutation_extra_loss_at_risk1_w = 6000.0;
    double spark_intensity = 0.0;

    // --------------------------------------------------------------
    // NB-418K6 source/calibration data used by Stage 6.10A.
    // --------------------------------------------------------------
    double emf_constant_per_flux = 110.727;      // Ce = 696/(2*pi)
    double flux_reference_current_a = 785.0;     // continuous field current
    double flux_reference_wb = 0.08625;          // effective EMF flux, derived
    double flux_curve_current_limit_a = 1500.0;
    double torque_calibration = 0.9867;

    double normal_field_command = 0.96;
    double op1_field_command = 0.70;
    double op2_field_command = 0.52;
    double op3_field_command = 0.43;

    /// Source-backed permanent shunt resistor (RO-R3 circuit, 20 C value).
    double permanent_field_shunt_ohm = 0.294;

    /// Equivalent total field-shunt resistances for OP stages. OP1 is close
    /// to the source OPS-438 0.021-ohm branch; OP2/OP3 are model-equivalent
    /// values selected to reproduce the specified 52/43 % ratios.
    double op1_field_shunt_ohm = 0.0253154;
    double op2_field_shunt_ohm = 0.0117536;
    double op3_field_shunt_ohm = 0.00818468;

    /// ISh-95 inductance: >=2.2 mH to 100 A, about 1.5 mH at 520 A.
    double ish_inductance_low_current_h = 0.0022;
    double ish_inductance_520a_h = 0.0015;

    double maximum_speed_rpm = 2040.0;
    double magnetic_loss_nominal_w = 7800.0;
    double mechanical_stray_loss_nominal_w = 3000.0;
    double nominal_speed_rpm = 915.0;

    /// Diagnostic-only model; does not trip GV or line contactors.
    double commutation_warning_level = 0.85;
    double current_derivative_scale_a_s = 8000.0;
    double field_derivative_scale_a_s = 4000.0;

    /// Legacy polynomial shape, now normalized to the NB-418K6 effective
    /// continuous-rating flux instead of using an arbitrary cPhi_nom.
    enum { APPROX_ORDER = 5 };
    std::array<double, APPROX_ORDER> a =
        {2.61, -3.00, 1.97, -0.66, 0.09};

    FieldMode field_mode = INDEPENDENT;

    // Diagnostics updated in preStep.
    double field_shunt_current_a = 0.0;
    double field_beta_actual = 0.0;
    int field_weak_stage = 0;
    bool field_transition_active = false;
    double field_shunt_resistance_ohm = 1.0e9;
    double field_shunt_inductance_h = 0.0;
    double magnetic_flux_wb = 0.0;
    double back_emf_v = 0.0;
    double saturation_ratio = 1.0;
    double magnetic_loss_w = 0.0;
    double mechanical_stray_loss_w = 0.0;
    double commutation_risk = 0.0;
    bool commutation_warning = false;
    bool overspeed = false;
    double dIa_dt_diag = 0.0;
    double dIf_dt_diag = 0.0;

    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

    double magneticFlux(double If) const;
    double cPhi(double If) const;
    double fieldShuntResistanceForCommand() const;
    double inductiveShuntL(double shunt_current_a) const;
    int detectFieldWeakStage(double beta_cmd) const;
    void calcSeriesDerivatives(const state_vector_t &Y,
                               double &dIa,
                               double &dIf) const;

    double calcCopperResistanceAt(double r_ref, double temperature_c) const
    {
        return std::max(
            1.0e-9,
            r_ref *
            (1.0 + copper_temperature_coeff *
             (temperature_c - resistance_reference_temperature_c)));
    }

    double brushVoltageDropForCurrent(double current_a) const;
    void updateBrushAndCollectorWear(double dt);
    void updateDetailedThermalStateFlags();
};

#endif // DC_MOTOR_H
