#include "vl80-thermal-node.h"

#include <algorithm>
#include <cmath>

VL80ThermalNode::VL80ThermalNode(QObject *parent)
    : Device(parent)
{
}

void VL80ThermalNode::step(double t, double dt)
{
    (void)t;

    const double safe_dt =
        std::max(0.0, dt);

    effective_conductance_w_per_k =
        natural_conductance_w_per_k +
        forced_conductance_w_per_k *
        forced_cooling_factor;

    const double delta_t =
        temperature_c -
        ambient_temperature_c;

    cooling_power =
        effective_conductance_w_per_k *
        delta_t;

    // If equipment is colder than ambient, ambient heats it.
    net_heating_power =
        loss_power -
        cooling_power;

    if (heat_capacity_j_per_k > 1.0)
    {
        temperature_c +=
            net_heating_power *
            safe_dt /
            heat_capacity_j_per_k;
    }

    // Avoid numerical drift below a very cold, physically meaningless value.
    temperature_c =
        std::max(
            temperature_c,
            ambient_temperature_c - 80.0);

    updateOutletAir();
    updateStates();
}

void VL80ThermalNode::updateOutletAir()
{
    outlet_air_rise_c = 0.0;
    outlet_air_temperature_c =
        ambient_temperature_c;

    const double q_m3_s =
        nominal_airflow_m3_min *
        forced_cooling_factor /
        60.0;

    if ((q_m3_s > 1.0e-6) &&
        (air_density_kg_m3 > 0.1) &&
        (air_cp_j_kg_k > 100.0))
    {
        const double air_heat_capacity_rate =
            air_density_kg_m3 *
            air_cp_j_kg_k *
            q_m3_s;

        outlet_air_rise_c =
            loss_power /
            air_heat_capacity_rate;

        outlet_air_temperature_c =
            ambient_temperature_c +
            outlet_air_rise_c;
    }
}

void VL80ThermalNode::updateStates()
{
    warning =
        temperature_c >=
        warning_temperature_c;

    if (!critical_latched &&
        temperature_c >=
        critical_temperature_c)
    {
        critical_latched = true;
    }

    if (critical_latched &&
        temperature_c <=
        reset_temperature_c)
    {
        critical_latched = false;
    }

    cooling_missing =
        (forced_conductance_w_per_k > 1.0) &&
        (loss_power >= cooling_required_loss_w) &&
        (forced_cooling_factor < 0.5);

    outlet_limit_exceeded = false;

    if ((outlet_air_rise_limit_c > 0.0) &&
        (outlet_air_rise_c >
         outlet_air_rise_limit_c))
    {
        outlet_limit_exceeded = true;
    }

    if ((outlet_air_temperature_limit_c > 0.0) &&
        (outlet_air_temperature_c >
         outlet_air_temperature_limit_c))
    {
        outlet_limit_exceeded = true;
    }

    if (temperature_c <= warning_temperature_c)
    {
        thermal_health = 1.0;
    }
    else if (temperature_c >= critical_temperature_c)
    {
        thermal_health = 0.0;
    }
    else
    {
        const double range =
            critical_temperature_c -
            warning_temperature_c;

        thermal_health =
            (range > 1.0e-6)
            ? 1.0 -
              (temperature_c -
               warning_temperature_c) /
              range
            : 0.0;
    }

    thermal_health =
        cut(thermal_health, 0.0, 1.0);
}

void VL80ThermalNode::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;
}

void VL80ThermalNode::ode_system(const state_vector_t &Y,
                                 state_vector_t &dYdt,
                                 double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80ThermalNode::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec, "InitialTemperatureC", temperature_c);
    cfg.getDouble(sec, "AmbientTemperatureC", ambient_temperature_c);

    cfg.getDouble(sec, "HeatCapacityJPerK", heat_capacity_j_per_k);
    cfg.getDouble(sec, "NaturalConductanceWPerK", natural_conductance_w_per_k);
    cfg.getDouble(sec, "ForcedConductanceWPerK", forced_conductance_w_per_k);

    cfg.getDouble(sec, "NominalAirflowM3Min", nominal_airflow_m3_min);
    cfg.getDouble(sec, "AirDensityKgM3", air_density_kg_m3);
    cfg.getDouble(sec, "AirCpJkgK", air_cp_j_kg_k);

    cfg.getDouble(sec, "OutletAirRiseLimitC", outlet_air_rise_limit_c);
    cfg.getDouble(sec, "OutletAirTemperatureLimitC", outlet_air_temperature_limit_c);

    cfg.getDouble(sec, "WarningTemperatureC", warning_temperature_c);
    cfg.getDouble(sec, "CriticalTemperatureC", critical_temperature_c);
    cfg.getDouble(sec, "ResetTemperatureC", reset_temperature_c);

    cfg.getDouble(sec, "CoolingRequiredLossW", cooling_required_loss_w);

    updateOutletAir();
    updateStates();
}
