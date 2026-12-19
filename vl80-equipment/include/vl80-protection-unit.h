#ifndef VL80_PROTECTION_UNIT_H
#define VL80_PROTECTION_UNIT_H
#include <device.h>
#include <array>
#include <cstdint>
class VL80ProtectionUnit:public Device
{
public:
    enum TripBits:std::uint32_t{
        TRIP_NONE=0,TRIP_RMT=1u<<0,TRIP_RP1=1u<<1,TRIP_RP2=1u<<2,TRIP_RP3=1u<<3,TRIP_RP4=1u<<4,
        TRIP_BRD61=1u<<5,TRIP_BRD62=1u<<6,TRIP_RZ88=1u<<7,TRIP_EKG204=1u<<8,TRIP_AUX113=1u<<9};
    VL80ProtectionUnit(QObject *parent=nullptr);~VL80ProtectionUnit() override=default;
    void setMotorCurrent(size_t,double);void setPrimaryCurrent(double v){primary_current=v;}
    void setBRDDifferentialCurrent(size_t,double);void setGroundFaultDetected(bool v){ground_fault_detected=v;}
    void setEKG204TripDetected(bool v){ekg204_trip_detected=v;}
    void setAuxCurrent(double v){aux_current=v;}
    void evaluate(bool reset_command);
    bool isProtectionChainOk() const{return trip_mask==TRIP_NONE;} bool isAnyTrip() const{return trip_mask!=TRIP_NONE;}
    bool isRMTTrip() const{return trip_mask&TRIP_RMT;} bool isRPTrip(size_t) const;bool isBRDTrip(size_t) const;
    bool isGroundTrip() const{return trip_mask&TRIP_RZ88;} bool isEKG204Trip() const{return trip_mask&TRIP_EKG204;}
    bool isAux113Trip() const{return trip_mask&TRIP_AUX113;}
    std::uint32_t getTripMask() const{return trip_mask;}
    double getPrimaryCurrent() const{return primary_current;}
    double getMotorCurrent(size_t) const;
    double getBRDDifferentialCurrent(size_t) const;
    double getRPThreshold() const{return rp_threshold;}
    double getRMTThreshold() const{return rmt_threshold;}
    double getBRDThreshold() const{return brd_threshold;}
    double getAux113Threshold() const{return aux113_threshold;}
    double getAuxCurrent() const{return aux_current;}
protected:
    void preStep(state_vector_t&,double) override;void ode_system(const state_vector_t&,state_vector_t&,double) override;
    void load_config(CfgReader&) override;
private:
    std::array<double,4> motor_current={0,0,0,0};std::array<double,2> brd_diff_current={0,0};
    double primary_current=0;bool ground_fault_detected=false,ekg204_trip_detected=false;
    double aux_current=0.0;
    double rp_threshold=1500,rmt_threshold=250,brd_threshold=500,aux113_threshold=3500;std::uint32_t trip_mask=TRIP_NONE;
    std::uint32_t instantaneousTripMask() const;
};
#endif
