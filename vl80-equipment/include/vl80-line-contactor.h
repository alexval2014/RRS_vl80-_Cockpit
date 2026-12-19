#ifndef VL80_LINE_CONTACTOR_H
#define VL80_LINE_CONTACTOR_H

#include <device.h>
#include <trigger.h>

class VL80LineContactor : public Device
{
public:
    enum FaultMode
    {
        FAULT_NORMAL = 0,
        FAULT_FAIL_OPEN = 1,
        FAULT_WELDED_CLOSED = 2
    };

    VL80LineContactor(QObject *parent = nullptr);
    ~VL80LineContactor() override = default;

    void setCommand(bool request_on, bool reclose_allowed);
    void setFaultMode(FaultMode value) { fault_mode = value; }
    FaultMode getFaultMode() const { return fault_mode; }

    bool getState() const { return state.getState(); }

    sound_state_t getSoundState(size_t idx = Trigger::CHANGE_SOUND) const override
    { return state.getSoundState(idx); }

    float getSoundSignal(size_t idx = Trigger::CHANGE_SOUND) const override
    { return state.getSoundSignal(idx); }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    Trigger state;
    bool request_on = false;
    bool reclose_allowed = false;
    FaultMode fault_mode = FAULT_NORMAL;
};

#endif
