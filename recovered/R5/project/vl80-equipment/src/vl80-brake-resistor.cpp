#include "vl80-brake-resistor.h"

VL80BrakeResistor::VL80BrakeResistor(QObject *parent) : Device(parent) {}

void VL80BrakeResistor::preStep(state_vector_t &Y, double t)
{
    (void)Y; (void)t;
    power = current * current * getResistance();
}

void VL80BrakeResistor::stepDiscrete(double t, double dt)
{
    (void)t;
    if (dt > 0.0) energy += power * dt;
}

void VL80BrakeResistor::ode_system(const state_vector_t &Y,
                                   state_vector_t &dYdt,
                                   double t)
{
    (void)Y; (void)dYdt; (void)t;
}

void VL80BrakeResistor::load_config(CfgReader &cfg)
{
    const QString sec = "Device";
    cfg.getDouble(sec, "ResistanceHigh", resistance_high);
    cfg.getDouble(sec, "ResistanceLow", resistance_low);
}
