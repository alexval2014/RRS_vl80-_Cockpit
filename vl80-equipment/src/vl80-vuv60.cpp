#include "vl80-vuv60.h"

#include <algorithm>
#include <cmath>

VL80VUV60::VL80VUV60(QObject *parent)
    : Device(parent)
{
}

void VL80VUV60::preStep(state_vector_t &Y, double t)
{
    (void)t;

    if (Y[0] < 0.0)
        Y[0] = 0.0;

    if (Y[0] > current_limit)
        Y[0] = current_limit;

    // Двухполупериодный управляемый выпрямитель с нулевой точкой:
    // максимальное среднее выпрямленное напряжение приближённо
    // 2*sqrt(2)/pi * U_rms ~= 0.9003 * U_rms.
    const double Udc_max =
        2.0 * std::sqrt(2.0) /
        3.14159265358979323846 *
        std::max(0.0, input_voltage_rms);

    output_voltage =
        enabled
        ? Udc_max * control
        : 0.0;
}

void VL80VUV60::ode_system(const state_vector_t &Y,
                           state_vector_t &dYdt,
                           double t)
{
    (void)t;

    const double L =
        std::max(field_inductance, 1.0e-6);

    dYdt[0] =
        (output_voltage -
         field_resistance * Y[0]) /
        L;
}

void VL80VUV60::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec, "InputVoltageRMS", input_voltage_rms);
    cfg.getDouble(sec, "FieldResistance", field_resistance);
    cfg.getDouble(sec, "FieldInductance", field_inductance);
    cfg.getDouble(sec, "CurrentLimit", current_limit);
}
