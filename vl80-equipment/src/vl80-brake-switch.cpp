#include "vl80-brake-switch.h"

#include <algorithm>

VL80BrakeSwitch::VL80BrakeSwitch(QObject *parent)
    : Device(parent)
{
}

void VL80BrakeSwitch::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;
}

void VL80BrakeSwitch::stepDiscrete(double t, double dt)
{
    (void)t;

    const bool want_brake = brake_request;

    if (state == TRACTION)
    {
        if (want_brake && power_circuit_deenergized)
        {
            state = TRANSITION_TO_BRAKE;
            transition_elapsed = 0.0;
        }
        return;
    }

    if (state == BRAKE)
    {
        if (!want_brake && power_circuit_deenergized)
        {
            state = TRANSITION_TO_TRACTION;
            transition_elapsed = 0.0;
        }
        return;
    }

    // Если во время перехода команда изменилась — завершаем переход
    // только после снятия силового тока, затем на следующем шаге
    // начнётся обратное переключение.
    if (!power_circuit_deenergized)
        return;

    transition_elapsed += std::max(0.0, dt);

    if (transition_elapsed < switch_time)
        return;

    if (state == TRANSITION_TO_BRAKE)
        state = BRAKE;
    else
        state = TRACTION;

    transition_elapsed = 0.0;
}

void VL80BrakeSwitch::ode_system(const state_vector_t &Y,
                                 state_vector_t &dYdt,
                                 double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80BrakeSwitch::load_config(CfgReader &cfg)
{
    cfg.getDouble("Device", "SwitchTime", switch_time);
}
