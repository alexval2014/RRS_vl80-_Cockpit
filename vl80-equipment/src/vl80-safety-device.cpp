#include "vl80-safety-device.h"

#include <algorithm>

VL80SafetyDevice::VL80SafetyDevice(QObject *parent) : Device(parent)
{
    epk_state.reset();

    connect(safety_timer, &Timer::process,
            this, &VL80SafetyDevice::onSafetyTimer);

    connect(pss_timer, &Timer::process,
            this, &VL80SafetyDevice::onPSSTimer);
}

void VL80SafetyDevice::step(double t, double dt)
{
    safety_timer->step(t, dt);
    pss_timer->step(t, dt);
    Device::step(t, dt);
}

void VL80SafetyDevice::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;

    if (!key_epk)
    {
        off_all_lamps();
        resetPSS();
        is_red.reset();
        epk_state.reset();
        return;
    }

    if (static_cast<int>(code_alsn) < static_cast<int>(old_code_alsn))
        setPSS();

    alsn_process(code_alsn);

    if (is_lamp_on(RED_LAMP))
    {
        is_red.set();
        setPSS();
        epk_state.reset();

        if (v_kmh > 21.0)
            return;
    }

    if (is_lamp_on(WHITE_LAMP) && !safety_timer->isStarted())
        safety_timer->start();

    if (is_lamp_on(RED_YELLOW_LAMP))
    {
        if (v_kmh > 61.0)
        {
            setPSS();
            epk_state.reset();
            return;
        }

        if (!safety_timer->isStarted())
            safety_timer->start();
    }

    if (is_lamp_on(YELLOW_LAMP) &&
        (v_kmh > 61.0) &&
        !safety_timer->isStarted())
    {
        safety_timer->start();
    }

    if (is_lamp_on(GREEN_LAMP))
        safety_timer->stop();

    if (v_kmh <= 5.0)
        safety_timer->stop();

    if (state_RB || state_RBS)
        resetPSS();

    if (state_RBS)
    {
        if (is_red.getState())
            is_red.reset();

        epk_state.set();
        resetPSS();
    }
}

void VL80SafetyDevice::ode_system(const state_vector_t &Y,
                                  state_vector_t &dYdt,
                                  double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80SafetyDevice::load_config(CfgReader &cfg)
{
    (void)cfg;
}

void VL80SafetyDevice::alsn_process(ALSN code)
{
    if (is_shunting_mode)
        code = ALSN::NO_CODE;

    switch (code)
    {
    case ALSN::NO_CODE:
        if (is_lamp_on(RED_YELLOW_LAMP))
        {
            lamp_on(RED_LAMP);
            is_red.set();
        }
        else if (!is_red.getState())
        {
            lamp_on(WHITE_LAMP);
        }
        break;

    case ALSN::RED_YELLOW:
        if (!is_lamp_on(RED_YELLOW_LAMP))
            setPSS();

        lamp_on(RED_YELLOW_LAMP);
        break;

    case ALSN::YELLOW:
        lamp_on(YELLOW_LAMP);
        break;

    case ALSN::GREEN:
        lamp_on(GREEN_LAMP);
        break;
    }
}

void VL80SafetyDevice::off_all_lamps()
{
    std::fill(lamps.begin(), lamps.end(), false);
}

void VL80SafetyDevice::lamp_on(size_t lamp_idx)
{
    off_all_lamps();
    lamps[lamp_idx] = true;
}

bool VL80SafetyDevice::is_lamp_on(size_t lamp_idx) const
{
    return lamps[lamp_idx];
}

void VL80SafetyDevice::setPSS()
{
    pss_lamp = 1.0f;

    if (!pss_timer->isStarted())
        pss_timer->start();
}

void VL80SafetyDevice::resetPSS()
{
    pss_lamp = 0.0f;
    pss_timer->stop();
}

void VL80SafetyDevice::onSafetyTimer()
{
    setPSS();
}

void VL80SafetyDevice::onPSSTimer()
{
    epk_state.reset();
}
