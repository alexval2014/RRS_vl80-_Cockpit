#ifndef VL80_SMOOTHING_REACTOR_H
#define VL80_SMOOTHING_REACTOR_H
#include <device.h>
class VL80SmoothingReactor:public Device
{
public:
    enum FaultMode{FAULT_NORMAL=0,FAULT_OPEN=1,FAULT_SHORT=2};
    VL80SmoothingReactor(QObject *parent=nullptr);~VL80SmoothingReactor() override=default;
    void setCurrent(double v){current=v;} void setTemperatureC(double v){temperature_c=v;}
    void setFaultMode(FaultMode v){fault_mode=v;}
    double getCurrent() const{return current;} double getInductance() const{return inductance;}
    double getVoltageDrop() const{return voltage_drop;} double getCopperLoss() const{return copper_loss;}
    double getThermalLossPower() const{return thermal_loss_power;}
    bool isOpenCircuit() const{return fault_mode==FAULT_OPEN;}
    double getResistance() const
    {
        if(fault_mode==FAULT_SHORT)return 1.0e-6;
        return qMax(1.0e-9,R_ref*(1.0+aluminium_temperature_coeff*(temperature_c-resistance_reference_temperature_c)));
    }
    void step(double,double) override;
protected:
    void preStep(state_vector_t&,double) override;void ode_system(const state_vector_t&,state_vector_t&,double) override;
    void load_config(CfgReader&) override;
private:
    double current=0,previous_current=0;bool first_step=true;
    double L_initial=.006,L_at_hour_current=.004,hour_current=1850,R_ref=.0068;
    double resistance_reference_temperature_c=20,aluminium_temperature_coeff=.00403,temperature_c=20;
    double nominal_thermal_loss_w=30000,nominal_thermal_current_a=1700,max_induced_voltage=350;
    double inductance=.006,voltage_drop=0,copper_loss=0,thermal_loss_power=0;FaultMode fault_mode=FAULT_NORMAL;
    double calcInductance(double) const;
};
#endif
