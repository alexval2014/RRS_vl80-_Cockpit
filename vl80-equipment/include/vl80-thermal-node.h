#ifndef VL80_THERMAL_NODE_H
#define VL80_THERMAL_NODE_H

#include <device.h>

class VL80ThermalNode : public Device
{
public:
    VL80ThermalNode(QObject *parent = nullptr);
    ~VL80ThermalNode() override = default;

    void setLossPower(double value)
    {
        loss_power = qMax(0.0, value);
    }

    void setForcedCoolingFactor(double value)
    {
        forced_cooling_factor = cut(value, 0.0, 1.0);
    }

    void setAmbientTemperature(double value)
    {
        ambient_temperature_c = value;
    }

    double getTemperatureC() const
    {
        return temperature_c;
    }

    double getAmbientTemperatureC() const
    {
        return ambient_temperature_c;
    }

    double getLossPower() const
    {
        return loss_power;
    }

    double getCoolingPower() const
    {
        return cooling_power;
    }

    double getNetHeatingPower() const
    {
        return net_heating_power;
    }

    double getForcedCoolingFactor() const
    {
        return forced_cooling_factor;
    }

    double getThermalHealth() const
    {
        return thermal_health;
    }

    double getOutletAirRiseC() const
    {
        return outlet_air_rise_c;
    }

    double getOutletAirTemperatureC() const
    {
        return outlet_air_temperature_c;
    }

    bool isWarning() const
    {
        return warning;
    }

    bool isCritical() const
    {
        return critical_latched;
    }

    bool isCoolingMissing() const
    {
        return cooling_missing;
    }

    bool isOutletLimitExceeded() const
    {
        return outlet_limit_exceeded;
    }

    double getWarningTemperatureC() const
    {
        return warning_temperature_c;
    }

    double getCriticalTemperatureC() const
    {
        return critical_temperature_c;
    }

    double getHeatCapacityJPerK() const
    {
        return heat_capacity_j_per_k;
    }

    double getEffectiveConductanceWPerK() const
    {
        return effective_conductance_w_per_k;
    }

    void step(double t, double dt) override;

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    double temperature_c = 20.0;
    double ambient_temperature_c = 20.0;

    double loss_power = 0.0;
    double cooling_power = 0.0;
    double net_heating_power = 0.0;

    double forced_cooling_factor = 0.0;

    /// Lumped thermal capacity. This is a model/calibration parameter.
    double heat_capacity_j_per_k = 100000.0;

    /// Natural cooling coefficient.
    double natural_conductance_w_per_k = 20.0;

    /// Additional cooling coefficient at nominal forced airflow.
    double forced_conductance_w_per_k = 0.0;

    double effective_conductance_w_per_k = 0.0;

    /// Nominal airflow for diagnostic outlet-air temperature.
    double nominal_airflow_m3_min = 0.0;

    /// Air properties used only for the diagnostic outlet-air estimate.
    double air_density_kg_m3 = 1.20;
    double air_cp_j_kg_k = 1005.0;

    double outlet_air_rise_limit_c = 0.0;
    double outlet_air_temperature_limit_c = 0.0;

    double outlet_air_rise_c = 0.0;
    double outlet_air_temperature_c = 20.0;

    /// Model thermal thresholds.
    double warning_temperature_c = 120.0;
    double critical_temperature_c = 150.0;
    double reset_temperature_c = 100.0;

    /// Loss threshold above which absence of required fan is diagnosed.
    double cooling_required_loss_w = 1000.0;

    bool warning = false;
    bool critical_latched = false;
    bool cooling_missing = false;
    bool outlet_limit_exceeded = false;

    double thermal_health = 1.0;

    void updateStates();
    void updateOutletAir();
};

#endif // VL80_THERMAL_NODE_H
