#pragma once
#include "vl80-rt-shadow-adapter.h"

namespace vl80_brake {
// Standalone diagnostic replay. Never drives brake equipment.
// Caller supplies experimental limits, not production settings.
struct RtShadowCycleResult {
    RtPreparation before, after;
    bool before_request_differs = false;
    bool after_request_differs = false;
    bool after_latch_differs = false;
};
class RtShadowCycle {
    RtPreparation state{};
public:
    RtShadowCycleResult observe(const RtShadowObservation &before,
                                const RtShadowObservation &after,
                                double dt, const RtPreparationLimits &limits)
    {
        state.observe(before.input, dt, limits);
        RtShadowCycleResult result{};
        result.before = state;
        result.before_request_differs =
            state.substitutionRequested() != before.raw.legacy_request;
        // Same simulation interval: do not charge dt twice.
        state.observe(after.input, 0.0, limits);
        result.after = state;
        result.after_request_differs =
            state.substitutionRequested() != after.raw.legacy_request;
        result.after_latch_differs =
            state.substitutionRequested() != after.raw.legacy_latch;
        return result;
    }
};
}
