#ifndef VL80_OIL_PUMP_H
#define VL80_OIL_PUMP_H

#include <device.h>

/// Физическая модель электронасоса 4ТТ-63/10.
///
/// 6.9D replaces the stage 6.2 first-order speed approximation with:
/// - 4-pole induction motor A42-4 / squirrel-cage rotor;
/// - Kloss torque-slip characteristic;
/// - centrifugal pump load proportional to speed^2;
/// - temperature-dependent transformer-oil viscosity correction;
/// - electrical current / PF / input power / copper losses;
/// - immersed-motor winding thermal state.
class VL80OilPump : public Device
{
public:
    VL80OilPump(QObject *parent = nullptr);
    ~VL80OilPump() override = default;

    void setPowerVoltage(double value) { U_power = value; }
    void setOilTemperatureC(double value) { oil_temperature_c = value; }

    bool isPowered() const { return is_powered; }
    bool isReady() const { return is_ready; }

    double getPowerVoltage() const { return U_power; }
    double getOmega() const { return getY(0); }
    double getSpeedRPM() const;
    double getSlip() const { return slip; }
    double getFlowM3h() const { return flow_m3h; }
    double getHeadM() const { return head_m; }

    double getCurrentA() const { return current_a; }
    double getActivePowerW() const { return active_power_w; }
    double getApparentPowerVA() const { return apparent_power_va; }
    double getPowerFactor() const { return power_factor; }

    double getElectromagneticTorqueNm() const { return motor_torque_nm; }
    double getPumpLoadTorqueNm() const { return pump_load_torque_nm; }
    double getHydraulicPowerW() const { return hydraulic_power_w; }

    double getOilTemperatureC() const { return oil_temperature_c; }
    double getOilViscosityCSt() const { return oil_viscosity_cst; }
    double getViscosityTorqueFactor() const { return viscosity_torque_factor; }
    double getViscosityFlowFactor() const { return viscosity_flow_factor; }

    double getStatorCopperLossW() const { return stator_copper_loss_w; }
    double getMotorLossW() const { return motor_loss_w; }
    double getMotorToOilHeatW() const { return motor_to_oil_heat_w; }
    double getMotorWindingTemperatureC() const { return getY(1); }
    double getOverloadRatio() const { return overload_ratio; }

    bool isOilTemperatureBelowPumpSpec() const { return oil_temperature_c < oil_temp_min_c; }
    bool isOilTemperatureAbovePumpSpec() const { return oil_temperature_c > oil_temp_max_c; }
    bool isColdStartForbidden() const { return oil_temperature_c < cold_start_forbidden_c; }
    bool isMotorStalled() const { return motor_stalled; }

    sound_state_t getSoundState(size_t idx = 0) const override;
    float getSoundSignal(size_t idx = 0) const override;

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    static double rpmToOmega(double rpm);
    static double omegaToRPM(double omega);
    double viscosityCSt(double temperature_c) const;
    double calculateMotorTorque(double omega, double voltage) const;
    double calculatePumpTorque(double omega, double temperature_c) const;
    double calculateCurrent(double omega, double voltage) const;

    double U_power = 0.0;
    double U_nom = 380.0;
    double U_min = 280.0;
    double U_max = 460.0;

    double rpm_sync = 1500.0;
    double rpm_nom = 1410.0;
    double omega_sync = 157.0796326795;
    double omega_nom = 147.6548547187;

    double shaft_power_nom_w = 2200.0;
    double current_nom_a = 7.5;
    double efficiency_nom = 0.55;
    double phase_resistance_20_ohm = 1.74;
    double copper_alpha = 0.00393;

    // MODEL/CALIBRATION: no locked-rotor current or inertia curve was found
    // in the source set used for this stage.
    double locked_rotor_current_a = 45.0;
    double torque_overload_factor = 2.0;
    double rotor_inertia_kgm2 = 0.12;
    double bearing_friction_nms = 0.001;

    double flow_nom_m3h = 63.0;
    double head_nom_m = 10.0;
    double oil_density_kgm3 = 850.0;

    // MODEL/CALIBRATION for viscosity influence on the centrifugal pump.
    double viscosity_torque_exponent = 0.20;
    double viscosity_flow_sensitivity = 0.35;
    double viscosity_reference_cst = 8.0;

    double oil_temp_min_c = -15.0;
    double oil_temp_max_c = 85.0;
    double cold_start_forbidden_c = -30.0;

    double ready_speed_ratio = 0.90;
    double ready_flow_ratio = 0.75;

    // Immersed motor thermal model (MODEL/CALIBRATION).
    double motor_thermal_capacity_j_per_k = 70000.0;
    double motor_to_oil_ua_w_per_k = 120.0;

    bool thermal_initialized = false;
    bool is_powered = false;
    bool is_ready = false;
    bool motor_stalled = false;

    double oil_temperature_c = 20.0;
    double slip = 1.0;
    double flow_m3h = 0.0;
    double head_m = 0.0;
    double current_a = 0.0;
    double active_power_w = 0.0;
    double apparent_power_va = 0.0;
    double power_factor = 0.0;
    double motor_torque_nm = 0.0;
    double pump_load_torque_nm = 0.0;
    double hydraulic_power_w = 0.0;
    double oil_viscosity_cst = 30.0;
    double viscosity_torque_factor = 1.0;
    double viscosity_flow_factor = 1.0;
    double stator_copper_loss_w = 0.0;
    double motor_loss_w = 0.0;
    double motor_to_oil_heat_w = 0.0;
    double overload_ratio = 0.0;

    double nominal_slip = 0.06;
    double nominal_torque_nm = 14.9;
    double max_torque_nm = 29.8;
    double critical_slip = 0.224;
    double nominal_active_current_a = 6.08;
    double nominal_reactive_current_a = 4.39;
    double slip_current_exponent = 0.71;
    double power_factor_nom = 0.81;
    double power_factor_start = 0.35;

    sound_state_t sound_state;
};

#endif // VL80_OIL_PUMP_H
