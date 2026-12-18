#include "vl80-rectifier.h"
#include <algorithm>
#include <cmath>

VL80Rectifier::VL80Rectifier(QObject *parent) : Device(parent) {}

void VL80Rectifier::preStep(state_vector_t &Y, double t)
{
    (void)Y; (void)t;

    if (fault_mode == FAULT_ARM_OPEN ||
        fault_mode == FAULT_ARM_SHORT)
    {
        U_out = 0.0;
        loss_power = 0.0;
        return;
    }

    U_out = std::max(0.0, coeff * U_in - internal_r * I_out);

    const double p_out = std::abs(U_out * I_out);
    loss_power = ((efficiency > 0.01) && (efficiency < 1.0))
        ? p_out * (1.0 / efficiency - 1.0)
        : 0.0;
}

void VL80Rectifier::ode_system(const state_vector_t &Y,
                               state_vector_t &dYdt,
                               double t)
{
    (void)Y; (void)dYdt; (void)t;
}

void VL80Rectifier::load_config(CfgReader &cfg)
{
    const QString sec = "Device";
    cfg.getDouble(sec, "Coeff", coeff);
    cfg.getDouble(sec, "InternalResistance", internal_r);
    cfg.getDouble(sec, "Efficiency", efficiency);
}
