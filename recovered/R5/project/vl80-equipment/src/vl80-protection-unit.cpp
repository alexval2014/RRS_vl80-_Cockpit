#include "vl80-protection-unit.h"
#include <cmath>
VL80ProtectionUnit::VL80ProtectionUnit(QObject *parent):Device(parent){}
void VL80ProtectionUnit::setMotorCurrent(size_t i,double v){if(i<motor_current.size())motor_current[i]=v;}
void VL80ProtectionUnit::setBRDDifferentialCurrent(size_t i,double v){if(i<brd_diff_current.size())brd_diff_current[i]=v;}
bool VL80ProtectionUnit::isRPTrip(size_t i) const{if(i>=4)return false;return trip_mask&(static_cast<std::uint32_t>(TRIP_RP1)<<i);}
bool VL80ProtectionUnit::isBRDTrip(size_t i) const{if(i>=2)return false;return trip_mask&(static_cast<std::uint32_t>(TRIP_BRD61)<<i);}
double VL80ProtectionUnit::getMotorCurrent(size_t i) const{return i<4?motor_current[i]:0;}
double VL80ProtectionUnit::getBRDDifferentialCurrent(size_t i) const{return i<2?brd_diff_current[i]:0;}
std::uint32_t VL80ProtectionUnit::instantaneousTripMask() const
{
    std::uint32_t m=TRIP_NONE;if(std::abs(primary_current)>=rmt_threshold)m|=TRIP_RMT;
    for(size_t i=0;i<4;++i)if(std::abs(motor_current[i])>=rp_threshold)m|=static_cast<std::uint32_t>(TRIP_RP1)<<i;
    for(size_t i=0;i<2;++i)if(std::abs(brd_diff_current[i])>=brd_threshold)m|=static_cast<std::uint32_t>(TRIP_BRD61)<<i;
    if(ground_fault_detected)m|=TRIP_RZ88;
    if(ekg204_trip_detected)m|=TRIP_EKG204;
    if(std::abs(aux_current)>=aux113_threshold)m|=TRIP_AUX113;
    return m;
}
void VL80ProtectionUnit::evaluate(bool reset){auto a=instantaneousTripMask();trip_mask|=a;if(reset&&a==TRIP_NONE)trip_mask=TRIP_NONE;}
void VL80ProtectionUnit::preStep(state_vector_t&,double){}void VL80ProtectionUnit::ode_system(const state_vector_t&,state_vector_t&,double){}
void VL80ProtectionUnit::load_config(CfgReader &cfg){const QString s="Device";cfg.getDouble(s,"RPThreshold",rp_threshold);cfg.getDouble(s,"RMTThreshold",rmt_threshold);cfg.getDouble(s,"BRDThreshold",brd_threshold);cfg.getDouble(s,"Aux113Threshold",aux113_threshold);}
