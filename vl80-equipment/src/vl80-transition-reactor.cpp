#include "vl80-transition-reactor.h"
#include <algorithm>
#include <cmath>
VL80TransitionReactor::VL80TransitionReactor(QObject *parent):Device(parent){}
void VL80TransitionReactor::preStep(state_vector_t &Y,double t)
{
    (void)Y;(void)t;
    if(fault_mode==FAULT_OPEN){circulating_current=0;voltage_drop=1.0e9;loss_power=0;return;}
    circulating_current=0.0;
    if((mode==VOLTAGE_DIVIDER)||(mode==COMMUTATION))
        if(X_branch>1e-9) circulating_current=std::min(current_limit,std::abs(section_voltage)/X_branch);
    if(fault_mode==FAULT_SHORT) circulating_current=current_limit;
    const double R=getResistance();
    voltage_drop=(fault_mode==FAULT_SHORT)?0.0:R*std::abs(load_current);
    loss_power=R*(load_current*load_current+circulating_current*circulating_current);
}
void VL80TransitionReactor::ode_system(const state_vector_t&,state_vector_t&,double){}
void VL80TransitionReactor::load_config(CfgReader &cfg)
{
    const QString s="Device";
    cfg.getDouble(s,"XBranch",X_branch);cfg.getDouble(s,"RBranch",R_branch_ref);
    cfg.getDouble(s,"CurrentLimit",current_limit);
    cfg.getDouble(s,"ResistanceReferenceTemperatureC",resistance_reference_temperature_c);
    cfg.getDouble(s,"AluminiumTemperatureCoeff",aluminium_temperature_coeff);
}
