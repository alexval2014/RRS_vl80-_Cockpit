#ifndef VL80_BURT125_H
#define VL80_BURT125_H

#include <device.h>

#include <algorithm>
#include <cmath>

class VL80BURT125 : public Device
{
public:
    VL80BURT125(QObject *parent = nullptr);
    ~VL80BURT125() override = default;

    void setEnabled(bool value) { enabled = value; }
    void setBrakePosition(int value) { brake_position = value; }
    void setBrakeTLevel(double value) { brake_t_level = cut(value, 0.0, 1.0); }
    void setForceSelector(int value);
    void setSpeedKmh(double value) { speed_kmh = std::abs(value); }
    void setActualBrakeForceN(double value) { actual_force_n = std::max(0.0, value); }
    void setMaxArmatureCurrent(double value) { max_armature_current = std::abs(value); }
    void setFieldCurrent(double value) { field_current = std::max(0.0, value); }

    double getVUVControl() const { return vuv_control; }

    double getTargetSpeedKmh() const { return target_speed_kmh; }
    double getSelectedForceTf() const { return selected_force_tf; }
    double getRequestedForceN() const { return requested_force_n; }

    double getArmatureCurrentLimit() const { return armature_current_limit; }
    double getFieldCurrentLimit() const { return field_current_limit; }

    bool isLowSpeedShuntRequested() const { return low_speed_shunt; }
    bool isLowSpeedSwitchTransition() const { return low_speed_switch_transition; }
    double getLowSpeedTimer() const { return low_speed_timer; }

    bool isArmatureLimitActive() const { return armature_limit_active; }
    bool isFieldLimitActive() const { return field_limit_active; }
    bool isHighSpeedCommutationLimitActive() const { return high_speed_limit_active; }

    double getForceErrorN() const { return force_error_n; }
    double getSpeedErrorKmh() const { return speed_error_kmh; }
    double getPTRamp() const { return pt_ramp; }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void stepDiscrete(double t, double dt) override;
    void load_config(CfgReader &cfg) override;

private:
    bool enabled = false;

    int brake_position = 0;
    double brake_t_level = 0.0;
    int force_selector = 0;

    double speed_kmh = 0.0;
    double actual_force_n = 0.0;
    double max_armature_current = 0.0;
    double field_current = 0.0;

    double selected_force_tf = 20.0;
    double target_speed_kmh = 110.0;
    double requested_force_n = 0.0;

    double armature_current_limit = 830.0;
    double field_current_limit = 1100.0;

    double vuv_control = 0.0;

    double force_error_n = 0.0;
    double speed_error_kmh = 0.0;

    double speed_integral_n = 0.0;

    bool low_speed_shunt = false;
    bool low_speed_switch_transition = false;
    double low_speed_timer = 0.0;

    bool armature_limit_active = false;
    bool field_limit_active = false;
    bool high_speed_limit_active = false;

    double pt_elapsed = 0.0;
    double pt_ramp = 0.0;

    // Настройки БУРТ
    double max_speed_setpoint_kmh = 110.0;
    double preliminary_force_tf = 12.0;

    double low_speed_on_kmh = 35.0;
    double low_speed_off_kmh = 40.0;
    double low_speed_delay = 1.0;
    double low_speed_derate = 0.65;

    double armature_limit_normal = 830.0;
    double armature_limit_high_speed = 300.0;
    double high_speed_begin_kmh = 85.0;
    double high_speed_full_kmh = 95.0;

    double field_limit = 1100.0;

    double pt_ramp_time = 1.5;

    double speed_kp = 14000.0;
    double speed_ki = 1800.0;

    double force_control_rate = 6.0e-6;
    double armature_limit_rate = 0.006;
    double field_limit_rate = 0.004;

    void resetController();
    double calculateArmatureLimit() const;
    double calculateSelectedForceTf() const;
};

#endif // VL80_BURT125_H
