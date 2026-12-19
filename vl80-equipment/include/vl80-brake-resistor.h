#ifndef VL80_BRAKE_RESISTOR_H
#define VL80_BRAKE_RESISTOR_H
#include <device.h>

class VL80BrakeResistor : public Device
{
public:
    enum FaultMode { FAULT_NORMAL=0, FAULT_OPEN=1, FAULT_SHORT=2 };

    VL80BrakeResistor(QObject *parent = nullptr);
    ~VL80BrakeResistor() override = default;

    void setLowSpeedShunt(bool value) { low_speed_shunt = value; }
    void setCurrent(double value) { current = value; }
    void setTemperatureC(double value) { temperature_c = value; }
    void setFaultMode(FaultMode value) { fault_mode = value; }

    double getTemperatureC() const { return temperature_c; }

    double getResistance() const
    {
        if (fault_mode == FAULT_OPEN) return 1.0e6;
        if (fault_mode == FAULT_SHORT) return 0.01;
        return low_speed_shunt ? resistance_low : resistance_high;
    }

    double getCurrent() const { return current; }
    double getPower() const { return power; }
    double getEnergy() const { return energy; }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y, state_vector_t &dYdt, double t) override;
    void stepDiscrete(double t, double dt) override;
    void load_config(CfgReader &cfg) override;

private:
    double resistance_high = 0.98;
    double resistance_low = 0.53;
    bool low_speed_shunt = false;
    double current = 0.0;
    double power = 0.0;
    double energy = 0.0;
    double temperature_c = 20.0;
    FaultMode fault_mode = FAULT_NORMAL;
};
#endif
