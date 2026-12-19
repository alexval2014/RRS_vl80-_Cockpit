#ifndef VL80_SAFETY_DEVICE_H
#define VL80_SAFETY_DEVICE_H

#include <device.h>
#include <ALSN-struct.h>
#include <physics.h>
#include <timer.h>
#include <trigger.h>

#include <array>

class VL80SafetyDevice : public Device
{
public:
    VL80SafetyDevice(QObject *parent = nullptr);
    ~VL80SafetyDevice() override = default;

    void step(double t, double dt) override;

    void setAlsnCode(ALSN code)
    {
        old_code_alsn = code_alsn;
        code_alsn = code;
    }

    void setRBstate(bool state) { state_RB = state; }
    void setRBSstate(bool state) { state_RBS = state; }
    void setKeyEPK(bool state) { key_epk = state; }
    void setShuntingModeState(bool state) { is_shunting_mode = state; }

    void setVelocity(double v_mps)
    {
        v_kmh = v_mps * Physics::kmh;
    }

    bool getEPKstate() const { return epk_state.getState(); }

    float getGreenLamp() const { return lamps[GREEN_LAMP] ? 1.0f : 0.0f; }
    float getYellowLamp() const { return lamps[YELLOW_LAMP] ? 1.0f : 0.0f; }
    float getRedYellowLamp() const { return lamps[RED_YELLOW_LAMP] ? 1.0f : 0.0f; }
    float getRedLamp() const { return lamps[RED_LAMP] ? 1.0f : 0.0f; }
    float getWhiteLamp() const { return lamps[WHITE_LAMP] ? 1.0f : 0.0f; }
    float getStatePSS() const { return pss_lamp; }

private:
    enum LampIndex
    {
        RED_LAMP = 0,
        RED_YELLOW_LAMP = 1,
        YELLOW_LAMP = 2,
        GREEN_LAMP = 3,
        WHITE_LAMP = 4
    };

    ALSN code_alsn = ALSN::NO_CODE;
    ALSN old_code_alsn = ALSN::NO_CODE;

    bool state_RB = false;
    bool state_RBS = false;
    double v_kmh = 0.0;
    bool key_epk = false;
    bool is_shunting_mode = false;

    Trigger is_red;
    std::array<bool, 5> lamps = {false, false, false, false, false};
    Trigger epk_state;

    Timer *safety_timer = new Timer(45.0, false);
    Timer *pss_timer = new Timer(8.0, false);
    float pss_lamp = 0.0f;

    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

    void alsn_process(ALSN code);
    void off_all_lamps();
    void lamp_on(size_t lamp_idx);
    bool is_lamp_on(size_t lamp_idx) const;

    void setPSS();
    void resetPSS();

private slots:
    void onSafetyTimer();
    void onPSSTimer();
};

#endif // VL80_SAFETY_DEVICE_H
