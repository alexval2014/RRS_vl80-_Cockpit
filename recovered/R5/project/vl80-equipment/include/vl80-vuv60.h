#ifndef VL80_VUV60_H
#define VL80_VUV60_H

#include <device.h>

class VL80VUV60 : public Device
{
public:
    VL80VUV60(QObject *parent = nullptr);
    ~VL80VUV60() override = default;

    void setEnabled(bool value)
    {
        enabled = value;
    }

    void setControl(double value)
    {
        control = cut(value, 0.0, 1.0);
    }

    void setInputVoltageRMS(double value)
    {
        input_voltage_rms = value;
    }

    double getControl() const
    {
        return control;
    }

    double getOutputVoltage() const
    {
        return output_voltage;
    }

    double getFieldCurrent() const
    {
        return getY(0);
    }

    double getInputVoltageRMS() const
    {
        return input_voltage_rms;
    }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    bool enabled = false;
    double control = 0.0;

    /// Номинальное действующее напряжение питания блока ВУВ-60.
    double input_voltage_rms = 175.0;

    /// Суммарное активное сопротивление последовательной цепи
    /// восьми обмоток возбуждения НБ-418К6.
    double field_resistance = 0.0632;

    /// Эквивалентная индуктивность последовательной цепи возбуждения.
    double field_inductance = 0.01264;

    /// Ограничение модели; штатный БУРТ ограничивает ток ниже.
    double current_limit = 1300.0;

    double output_voltage = 0.0;
};

#endif // VL80_VUV60_H
