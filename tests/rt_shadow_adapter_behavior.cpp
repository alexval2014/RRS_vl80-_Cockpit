#include "vl80-rt-shadow-adapter.h"
#include <cstdlib>
#include <iostream>

using namespace vl80_brake;
int main()
{
    const RtPreparationLimits limits{1,4,2,1}; // стендовые, не эксплуатационные
    int checks=0;
    auto check=[&](bool ok,const char *why) {
        ++checks;
        if (!ok) { std::cerr<<"FAIL: "<<why<<'\n'; std::exit(1); }
    };
    RtShadowAdapter a;
    RtPreparation p;
    RtShadowSnapshot s;
    auto reset=[&] {
        a={}; p={}; s={};
        s.source=RtSource::Master; s.session=42; s.command_valid=true;
        s.pair_present=s.source_permitted=s.master_key=true;
        s.gv_on=s.vup1_closed=s.vup2_closed=s.aux_permitted=true;
        s.position=2;
    };
    auto pre=[&](double dt=0) {
        a.beginStep(s); p.observe(a.before.input,dt,limits);
    };
    auto post=[&] {
        a.endStep(s); p.observe(a.after.input,0,limits);
    };
    auto fail=[&](RtFailure f,const char *why) {
        check(p.phase==RtPhase::Failed && p.failure==f,why);
    };
    auto mature=[&] {
        s.actual_ack=s.ekg_zero=s.switch_brake=s.excitation_closed=true;
        s.brake_motor_mode=s.all_lk_closed=true; pre();
    };

    reset(); pre(); check(p.phase==RtPhase::AwaitAck,"new PT waits for ACK");
    pre(.25); post(); check(p.phase_elapsed==.25,"pre/post counts time once");
    s.actual_ack=true; post(); check(p.phase==RtPhase::AwaitSwitch,"post ACK");
    s.switch_brake=true; post(); check(p.phase==RtPhase::AwaitSwitch,"EKG not zero");
    s.ekg_zero=true; pre(); check(p.phase==RtPhase::AwaitExcitation,"switch ready");
    s.excitation_closed=true; s.all_lk_closed=true; post();
    check(p.phase==RtPhase::AwaitLK,"traction LK not accepted");
    s.brake_motor_mode=true; post(); check(p.chainReady(),"brake LK ready");
    check(a.before.input.switch_ready && !a.before.input.excitation_ready &&
          a.after.input.lk_ready,"preserve before and after");
    s.position=1; pre(); check(p.chainReady(),"P preserves episode");
    s.command_valid=false; pre(); fail(RtFailure::LostDemand,"loss after PT to P");
    s.command_valid=true; s.position=0; pre(); check(p.phase==RtPhase::Idle,"valid zero resets");

    for(int pos : {0,1}) {
        reset(); s.position=pos; s.actual_ack=true; pre();
        check(p.phase==RtPhase::Idle,"no episode before PT");
        s.actual_ack=false; s.position=2; pre();
        check(a.before.input.ack_previously_seen,"ACK history before PT");
        fail(RtFailure::AckLost,"known ACK loss is not startup wait");
    }
    reset(); s.position=0; s.actual_ack=true; pre();
    s.session=43; s.actual_ack=false; s.position=2; pre();
    check(!a.before.input.ack_previously_seen && p.phase==RtPhase::AwaitAck,"new session clears ACK history");
    reset(); s.position=1; s.actual_ack=true; pre();
    s.source=RtSource::Follower; s.position=2; s.actual_ack=false; pre();
    check(!a.before.input.ack_previously_seen && p.phase==RtPhase::AwaitAck,"new role clears ACK history");
    reset(); mature(); s.session++; pre(); fail(RtFailure::LostDemand,"session changed during RT");
    reset(); mature(); s.source=RtSource::Follower; pre(); fail(RtFailure::LostDemand,"role changed during RT");
    reset(); mature(); s.source=RtSource::Follower; s.position=0; pre();
    check(p.phase==RtPhase::Idle,"valid zero new source resets");
    reset(); mature(); s.pair_present=false; s.session=0; pre(); fail(RtFailure::PairLost,"master pair lost");
    reset(); mature(); s.pair_present=false; s.session=0; s.position=0; pre();
    check(p.phase==RtPhase::Idle,"local zero without pair");
    reset(); s.source=RtSource::Follower; s.master_key=false; mature();
    check(p.chainReady(),"follower does not need EPK key");
    s.source_permitted=false; s.position=0; pre(); fail(RtFailure::LostDemand,"unaccepted follower zero");
    reset(); mature(); s.position=4; pre(); fail(RtFailure::LostDemand,"invalid position active");
    reset(); mature(); s.position=-1; pre(); fail(RtFailure::LostDemand,"negative position active");
    reset(); s.position=0; s.command_valid=false; s.lost_demand=true; pre();
    fail(RtFailure::LostDemand,"legacy loss not zero");
    reset(); mature(); s.emergency=true; s.position=0; pre();
    fail(RtFailure::Emergency,"emergency before zero");

    for(int n=0;n<7;++n) {
        reset(); s.actual_ack=true; pre();
        switch(n) {
            case 0: s.gv_on=false; break;
            case 1: s.vup1_closed=false; break;
            case 2: s.vup2_closed=false; break;
            case 3: s.protection_trip=true; break;
            case 4: s.apparatus_fault=true; break;
            case 5: s.aux_permitted=false; break;
            case 6: s.master_key=false; break;
        }
        post(); fail(RtFailure::HardFault,"physical fault immediate after step");
    }
    reset(); s.legacy_request=s.legacy_latch=s.gv_return=true; pre();
    check(p.phase==RtPhase::AwaitAck && !a.before.input.hard_fault &&
          a.before.raw.legacy_latch,"legacy latch/GV return not candidate fault/reset");
    s.actual_ack=true; post(); check(p.phase==RtPhase::AwaitSwitch,"legacy latch not authority");
    s.vup2_closed=false; post(); fail(RtFailure::HardFault,"physical VUP loss despite legacy separation");
    s.gv_return=true; s.vup2_closed=true; pre();
    fail(RtFailure::HardFault,"GV return does not clear failure");
    reset(); s.actual_ack=true; pre(); s.actual_ack=false; post();
    fail(RtFailure::AckLost,"ACK lost inside step");
    reset(); mature(); s.all_lk_closed=false; post(); fail(RtFailure::LkLost,"LK lost inside step");
    reset(); mature(); s.excitation_closed=false; post(); fail(RtFailure::ExcitationLost,"excitation lost inside step");
    reset(); mature(); s.switch_brake=false; post(); fail(RtFailure::SwitchLost,"switch lost inside step");
    reset(); pre(); pre(1); fail(RtFailure::Deadline,"explicit test timeout");
    std::cout<<checks<<" RT shadow adapter checks PASS\n";
}
