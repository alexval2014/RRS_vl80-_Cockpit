#ifndef VL80_BRAKE_SWITCH_H
#define VL80_BRAKE_SWITCH_H

#include <device.h>

class VL80BrakeSwitch : public Device
{
public:
    enum State
    {
        TRACTION = 0,
        TRANSITION_TO_BRAKE = 1,
        BRAKE = 2,
        TRANSITION_TO_TRACTION = 3
    };

    VL80BrakeSwitch(QObject *parent = nullptr);
    ~VL80BrakeSwitch() override = default;

    void requestBrake(bool value)
    {
        brake_request = value;
    }

    /// Переключение 49/50 разрешено только при снятом токе ЛК51..54.
    void setPowerCircuitDeenergized(bool value)
    {
        power_circuit_deenergized = value;
    }

    bool isBrakePosition() const
    {
        return state == BRAKE;
    }

    bool isTractionPosition() const
    {
        return state == TRACTION;
    }

    bool isTransition() const
    {
        return (state == TRANSITION_TO_BRAKE) ||
               (state == TRANSITION_TO_TRACTION);
    }

    State getState() const
    {
        return state;
    }

    double getTransitionProgress() const
    {
        if (!isTransition() || switch_time <= 1.0e-9)
            return isBrakePosition() ? 1.0 : 0.0;

        return transition_elapsed / switch_time;
    }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void stepDiscrete(double t, double dt) override;
    void load_config(CfgReader &cfg) override;

private:
    bool brake_request = false;
    bool power_circuit_deenergized = false;

    State state = TRACTION;

    double switch_time = 0.40;
    double transition_elapsed = 0.0;
};

#endif // VL80_BRAKE_SWITCH_H
