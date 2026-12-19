#include "vl80-smoothing-reactor.h"
#include <algorithm>
#include <cmath>
VL80SmoothingReactor::VL80SmoothingReactor(QObject *parent):Device(parent){}
double VL80SmoothingReactor::calcInductance(double i) const
{
    if(hour_current<=1e-9)return L_at_hour_current;
    double k=std::clamp(i/hour_current,0.0,1.0);return L_initial+(L_at_hour_current-L_initial)*k;
}
void VL80SmoothingReactor::step(double t,double dt)
{
    (void)t;
    if(fault_mode==FAULT_OPEN){voltage_drop=1e9;copper_loss=thermal_loss_power=0;return;}
    if(fault_mode==FAULT_SHORT){voltage_drop=0;copper_loss=thermal_loss_power=0;previous_current=current;return;}
    inductance=calcInductance(std::abs(current));
    if(first_step){previous_current=current;first_step=false;}
    double didt=(current-previous_current)/std::max(dt,1e-6);
    double induced=std::clamp(inductance*didt,-max_induced_voltage,max_induced_voltage);
    double R=getResistance();voltage_drop=R*current+induced;copper_loss=R*current*current;
    thermal_loss_power=copper_loss;
    if(nominal_thermal_current_a>1){double k=std::abs(current)/nominal_thermal_current_a;
        thermal_loss_power=std::max(thermal_loss_power,nominal_thermal_loss_w*k*k);}
    previous_current=current;
}
void VL80SmoothingReactor::preStep(state_vector_t&,double){}
void VL80SmoothingReactor::ode_system(const state_vector_t&,state_vector_t&,double){}
void VL80SmoothingReactor::load_config(CfgReader &cfg)
{
    const QString s="Device";cfg.getDouble(s,"LInitial",L_initial);cfg.getDouble(s,"LAtHourCurrent",L_at_hour_current);
    cfg.getDouble(s,"HourCurrent",hour_current);cfg.getDouble(s,"Resistance",R_ref);
    cfg.getDouble(s,"ResistanceReferenceTemperatureC",resistance_reference_temperature_c);
    cfg.getDouble(s,"AluminiumTemperatureCoeff",aluminium_temperature_coeff);
    cfg.getDouble(s,"NominalThermalLossW",nominal_thermal_loss_w);cfg.getDouble(s,"NominalThermalCurrentA",nominal_thermal_current_a);
    cfg.getDouble(s,"MaxInducedVoltage",max_induced_voltage);
}
