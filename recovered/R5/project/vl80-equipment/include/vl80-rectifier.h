#ifndef VL80_RECTIFIER_H
#define VL80_RECTIFIER_H

#include <device.h>

class VL80Rectifier : public Device
{
public:
    enum FaultMode
    {
        FAULT_NORMAL = 0,
        FAULT_ARM_OPEN = 1,
        FAULT_ARM_SHORT = 2
    };

    VL80Rectifier(QObject *parent = nullptr);
    ~VL80Rectifier() override = default;

    void setInputVoltage(double value) { U_in = value; }
    void setOutputCurrent(double value) { I_out = value; }
    void setFaultMode(FaultMode value) { fault_mode = value; }
    FaultMode getFaultMode() const { return fault_mode; }

    double getOutputVoltage() const { return U_out; }
    double getOutputCurrent() const { return I_out; }
    double getLossPower() const { return loss_power; }
    double getEfficiency() const { return efficiency; }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y, state_vector_t &dYdt, double t) override;
    void load_config(CfgReader &cfg) override;

private:
    double coeff = 0.90;
    double internal_r = 0.086;
    double efficiency = 0.99;
    double U_in = 0.0;
    double I_out = 0.0;
    double U_out = 0.0;
    double loss_power = 0.0;
    FaultMode fault_mode = FAULT_NORMAL;
};

#endif
