#include "vl80-rt-preparation.h"
#include "vl80-brake-latch.h"
#include <cstdlib>
#include <iostream>
#include <limits>

int main()
{
    using namespace vl80_brake;
    // Искусственные сроки для проверки алгоритма, не параметры локомотива.
    const RtPreparationLimits limits{1, 4, 2, 1};
    int checks = 0;
    auto check = [&](bool ok, const char *name) {
        ++checks;
        if (!ok) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); }
    };
    RtPreparation s;
    RtPreparationInput i;
    auto update = [&](double dt=0) { s.observe(i, dt, limits); };
    auto baseline = [&] {
        s = {}; i = {}; i.command_valid = true;
        i.service_demand = true; i.pair_present = true;
    };
    auto ready = [&] {
        baseline(); i.ack = i.switch_ready = i.excitation_ready = i.lk_ready = true;
        update();
    };
    auto expect = [&](RtPhase p, RtFailure f, const char *name) {
        check(s.phase == p && s.failure == f &&
              s.substitutionRequested() == (p == RtPhase::Failed) &&
              s.chainReady() == (p == RtPhase::ChainReady), name);
    };

    baseline(); update(); expect(RtPhase::AwaitAck, RtFailure::None, "await ACK");
    update(.5); expect(RtPhase::AwaitAck, RtFailure::None, "normal ACK delay");
    update(); check(s.phase_elapsed == .5, "post-step does not count time twice");
    i.ack = true; update(.25); expect(RtPhase::AwaitSwitch, RtFailure::None, "ACK received");
    update(3); expect(RtPhase::AwaitSwitch, RtFailure::None, "normal EKG/switch delay");
    i.switch_ready = true; update(.5); expect(RtPhase::AwaitExcitation, RtFailure::None, "switch done");
    update(1); expect(RtPhase::AwaitExcitation, RtFailure::None, "normal SME excitation delay");
    i.excitation_ready = true; update(.5); expect(RtPhase::AwaitLK, RtFailure::None, "excitation done");
    i.lk_ready = true; update(.5); expect(RtPhase::ChainReady, RtFailure::None, "chain ready");
    update(100); expect(RtPhase::ChainReady, RtFailure::None, "ready has no startup timeout");
    i.lk_ready = false; update(); expect(RtPhase::Failed, RtFailure::LkLost, "LK loss immediate");
    i.lk_ready = true; update(); expect(RtPhase::Failed, RtFailure::LkLost, "no automatic retry");
    i.service_demand = false; update(); expect(RtPhase::Failed, RtFailure::LkLost, "P not reset");
    i.explicit_zero = true; update(); expect(RtPhase::Idle, RtFailure::None, "valid zero resets");

    // Связка проекта с рабочей защёлкой: задержка разрешённых этапов
    // не должна фиксировать замещение; настоящий отказ обязан фиксировать.
    baseline(); update();
    bool trial_latch=false, trial_armed=false;
    updateSubstitutionLatch(true,s.substitutionRequested(),false,false,true,true,
                            trial_latch,trial_armed);
    check(!trial_latch && !trial_armed, "normal preparation does not latch");
    i.pair_present=false; update();
    updateSubstitutionLatch(true,s.substitutionRequested(),false,false,true,true,
                            trial_latch,trial_armed);
    check(trial_latch && !trial_armed, "pair loss immediately latches");

    // Отдельные сроки каждого этапа, в том числе подтверждение на границе.
    for (int stage=0; stage<4; ++stage) {
        baseline();
        i.ack = stage >= 1; i.switch_ready = stage >= 2; i.excitation_ready = stage >= 3;
        update();
        const double timeout = stage == 0 ? limits.ack : stage == 1 ? limits.switching :
                               stage == 2 ? limits.excitation : limits.lk;
        update(timeout / 2);
        check(!s.substitutionRequested(), "wait below deadline");
        update(timeout / 2);
        expect(RtPhase::Failed, RtFailure::Deadline, "deadline reached");
    }
    baseline(); update(); i.ack = true; update(limits.ack);
    expect(RtPhase::Failed, RtFailure::Deadline, "late ACK exactly at deadline");
    baseline(); update(); update(.75); i.service_demand=false; update(.25);
    expect(RtPhase::Failed, RtFailure::Deadline, "P cycling cannot extend waiting");

    // Каждый немедленный отказ в каждой фазе подготовки и в готовом режиме.
    for (int stage=0; stage<5; ++stage) {
        for (int fault=0; fault<5; ++fault) {
            baseline();
            i.ack=stage>=1; i.switch_ready=stage>=2;
            i.excitation_ready=stage>=3; i.lk_ready=stage>=4; update();
            RtFailure reason = RtFailure::None;
            switch (fault) {
            case 0: i.lost_demand=true; reason=RtFailure::LostDemand; break;
            case 1: i.emergency=true; reason=RtFailure::Emergency; break;
            case 2: i.command_valid=false; reason=RtFailure::InvalidCommand; break;
            case 3: i.hard_fault=true; reason=RtFailure::HardFault; break;
            case 4: i.pair_present=false; reason=RtFailure::PairLost; break;
            }
            update(); expect(RtPhase::Failed, reason, "hard failure overrides wait");
        }
    }
    baseline(); i.ack_previously_seen=true; update();
    expect(RtPhase::Failed, RtFailure::AckLost, "prior ACK loss before PT");
    baseline(); i.ack=true; update(); i.ack=false; update();
    expect(RtPhase::Failed, RtFailure::AckLost, "ACK loss during switch wait");
    baseline(); i.ack=i.switch_ready=true; update(); i.switch_ready=false; update();
    expect(RtPhase::Failed, RtFailure::SwitchLost, "switch loss during excitation wait");
    baseline(); i.ack=i.switch_ready=i.excitation_ready=true; update(); i.excitation_ready=false; update();
    expect(RtPhase::Failed, RtFailure::ExcitationLost, "excitation loss during LK wait");
    ready(); i.ack=false; update(); expect(RtPhase::Failed, RtFailure::AckLost, "ACK loss in ready");
    ready(); i.switch_ready=false; update(); expect(RtPhase::Failed, RtFailure::SwitchLost, "switch loss in ready");
    ready(); i.excitation_ready=false; update(); expect(RtPhase::Failed, RtFailure::ExcitationLost, "excitation loss in ready");

    baseline(); update(-1); expect(RtPhase::Failed, RtFailure::InvalidTiming, "negative dt");
    baseline(); update(std::numeric_limits<double>::quiet_NaN());
    expect(RtPhase::Failed, RtFailure::InvalidTiming, "NaN dt");
    baseline(); s.observe(i, 0, {1, 0, 2, 1});
    expect(RtPhase::Failed, RtFailure::InvalidTiming, "invalid limit");
    baseline(); s.observe(i, 0, {1, 4, 2, std::numeric_limits<double>::infinity()});
    expect(RtPhase::Failed, RtFailure::InvalidTiming, "infinite limit");
    s={}; i={}; i.emergency=true; update();
    expect(RtPhase::Idle, RtFailure::None, "idle emergency remains independent");
    bool latched=false, armed=false;
    updateSubstitutionLatch(false,s.substitutionRequested(),i.emergency,false,true,true,latched,armed);
    check(latched && !armed, "production emergency latch independent");
    i.lost_demand=true; i.explicit_zero=true; i.command_valid=true; update();
    expect(RtPhase::Failed, RtFailure::LostDemand, "loss overrides contradictory zero");
    i.lost_demand=false; update(); expect(RtPhase::Failed, RtFailure::LostDemand, "emergency blocks reset");
    i.emergency=false; i.command_valid=false; update(); expect(RtPhase::Failed, RtFailure::LostDemand, "invalid zero cannot reset");
    i.command_valid=true; update(); expect(RtPhase::Idle, RtFailure::None, "only explicit valid zero releases prototype");
    // Рабочая защёлка остаётся владельцем восстановления давления.
    updateSubstitutionLatch(false,s.substitutionRequested(),false,true,true,false,latched,armed);
    check(latched && armed, "pressure recovery still required");
    updateSubstitutionLatch(false,s.substitutionRequested(),false,true,true,true,latched,armed);
    check(!latched && !armed, "pressure recovery complete");
    std::cout << "RT preparation prototype PASS: " << checks << " checks\n";
}
