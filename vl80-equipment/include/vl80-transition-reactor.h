#ifndef VL80_TRANSITION_REACTOR_H
#define VL80_TRANSITION_REACTOR_H
#include <device.h>

class VL80TransitionReactor : public Device
{
public:
    enum Mode { BYPASSED=0, CURRENT_DIVIDER=1, VOLTAGE_DIVIDER=2, COMMUTATION=3 };
    enum FaultMode { FAULT_NORMAL=0, FAULT_OPEN=1, FAULT_SHORT=2 };

    VL80TransitionReactor(QObject *parent=nullptr);
    ~VL80TransitionReactor() override=default;

    void setMode(int v){mode=v;}
    void setLoadCurrent(double v){load_current=v;}
    void setSectionVoltage(double v){section_voltage=v;}
    void setTemperatureC(double v){temperature_c=v;}
    void setFaultMode(FaultMode v){fault_mode=v;}

    int getMode() const{return mode;}
    double getCirculatingCurrent() const{return circulating_current;}
    double getVoltageDrop() const{return voltage_drop;}
    double getLossPower() const{return loss_power;}
    bool isOpenCircuit() const{return fault_mode==FAULT_OPEN;}
    bool isShortCircuit() const{return fault_mode==FAULT_SHORT;}

    double getResistance() const
    {
        if(fault_mode==FAULT_SHORT) return 1.0e-6;
        return qMax(1.0e-9,R_branch_ref*(1.0+aluminium_temperature_coeff*
            (temperature_c-resistance_reference_temperature_c)));
    }

protected:
    void preStep(state_vector_t&,double) override;
    void ode_system(const state_vector_t&,state_vector_t&,double) override;
    void load_config(CfgReader&) override;

private:
    int mode=BYPASSED;
    double load_current=0.0,section_voltage=0.0,X_branch=0.12;
    double R_branch_ref=0.0018,resistance_reference_temperature_c=20.0;
    double aluminium_temperature_coeff=0.00403,temperature_c=20.0;
    double current_limit=1200.0,circulating_current=0.0,voltage_drop=0.0,loss_power=0.0;
    FaultMode fault_mode=FAULT_NORMAL;
};
#endif
