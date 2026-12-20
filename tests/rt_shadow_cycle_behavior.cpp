#include "vl80-rt-shadow-cycle.h"
#include <cassert>
#include <iostream>
using namespace vl80_brake;
int main()
{
    RtShadowCycle cycle;
    const RtPreparationLimits limits{1, 4, 2, 1}; // test only
    RtShadowObservation s{};
    s.input.command_valid = true;
    s.input.service_demand = true;
    s.input.pair_present = true;
    s.raw.legacy_request = true;
    auto r = cycle.observe(s,s,0.25,limits);
    assert(r.after.phase == RtPhase::AwaitAck);
    assert(r.after.phase_elapsed == 0);
    assert(r.before_request_differs && r.after_request_differs);
    r = cycle.observe(s,s,0.25,limits);
    assert(r.before.phase_elapsed == 0.25);
    assert(r.after.phase_elapsed == 0.25);
    auto a = s;
    a.input.ack = true;
    r = cycle.observe(s,a,0.25,limits);
    assert(r.before.phase_elapsed == 0.5);
    assert(r.after.phase == RtPhase::AwaitSwitch);
    assert(r.after.phase_elapsed == 0);
    r = cycle.observe(a,a,0.5,limits);
    assert(r.after.phase_elapsed == 0.5);
    auto fault = a;
    fault.input.hard_fault = true;
    fault.raw.legacy_request = false;
    r = cycle.observe(a,fault,0.25,limits);
    assert(r.before.phase == RtPhase::AwaitSwitch);
    assert(r.after.failure == RtFailure::HardFault);
    assert(r.after_request_differs && r.after_latch_differs);
    auto zero = s;
    zero.input.service_demand = false;
    zero.input.explicit_zero = true;
    r = cycle.observe(zero,zero,0.25,limits);
    assert(r.after.phase == RtPhase::Idle);
    r = cycle.observe(s,s,0.25,limits);
    r = cycle.observe(s,s,0.5,limits);
    r = cycle.observe(s,s,0.5,limits);
    assert(r.after.failure == RtFailure::Deadline);
    std::cout << "RT shadow cycle PASS (14 assertions)\n";
}
