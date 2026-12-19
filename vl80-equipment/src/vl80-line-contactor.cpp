#include "vl80-line-contactor.h"

VL80LineContactor::VL80LineContactor(QObject *parent)
    : Device(parent)
{
}

void VL80LineContactor::setCommand(bool request,
                                   bool allow_reclose)
{
    request_on = request;
    reclose_allowed = allow_reclose;
}

void VL80LineContactor::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;

    if (fault_mode == FAULT_FAIL_OPEN)
    {
        state.reset();
        return;
    }

    if (fault_mode == FAULT_WELDED_CLOSED)
    {
        state.set();
        return;
    }

    if (!request_on)
    {
        state.reset();
        return;
    }

    if (state.getState())
        return;

    if (reclose_allowed)
        state.set();
}

void VL80LineContactor::ode_system(const state_vector_t &Y,
                                   state_vector_t &dYdt,
                                   double t)
{
    (void)Y; (void)dYdt; (void)t;
}

void VL80LineContactor::load_config(CfgReader &cfg)
{
    (void)cfg;
}
