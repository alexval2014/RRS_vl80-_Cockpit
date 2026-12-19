#include "vl80s.h"

#include "vl80-protection-unit.h"

#include <automatic-train-stop.h>
#include <vl80-out-signals.h>

void VL80s::stepProtectionOutput()
{
    analogSignal[OUT_VL80_GV_PROTECTION_CHAIN_OK] =
        gv_protection_chain_ok ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_LK_OIL_INTERLOCK_OK] =
        lk_oil_interlock_ok ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_LK_VU61_INTERLOCK_OK] =
        lk_vu61_interlock_ok ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_LK_VU62_INTERLOCK_OK] =
        lk_vu62_interlock_ok ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_OIL_CONTACTOR_133] =
        oil_pump_command ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RELAY_247_BYPASS] =
        low_oil_temp_bypass ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_MV3_CONTACTOR_129] =
        fan_command[FAN3_IDX] ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_MV4_CONTACTOR_130] =
        fan_command[FAN4_IDX] ? 1.0f : 0.0f;

    for (size_t i = 0; i < lk_permission.size(); ++i)
        analogSignal[OUT_VL80_LK51_PERMISSION + i] =
            lk_permission[i] ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PRIMARY_CURRENT_EST_A] =
        static_cast<float>(primary_current_estimate);

    analogSignal[OUT_VL80_RMT_TRIP] =
        traction_protection->isRMTTrip() ? 1.0f : 0.0f;

    for (size_t i = 0; i < 4; ++i)
        analogSignal[OUT_VL80_RP1_TRIP + i] =
            traction_protection->isRPTrip(i) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_BRD61_TRIP] =
        traction_protection->isBRDTrip(VU1) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_BRD62_TRIP] =
        traction_protection->isBRDTrip(VU2) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RZ88_TRIP] =
        traction_protection->isGroundTrip() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_ANY_TRACTION_PROTECTION_TRIP] =
        traction_protection->isAnyTrip() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PROTECTION_TRIP_MASK] =
        static_cast<float>(traction_protection->getTripMask());

    analogSignal[OUT_VL80_BRD61_DIFF_CURRENT_A] =
        static_cast<float>(
            traction_protection->getBRDDifferentialCurrent(VU1));

    analogSignal[OUT_VL80_BRD62_DIFF_CURRENT_A] =
        static_cast<float>(
            traction_protection->getBRDDifferentialCurrent(VU2));

    analogSignal[OUT_VL80_GROUND_FAULT_MODEL_ACTIVE] =
        traction_protection->isGroundTrip() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_GV_RETURN_RESET_COMMAND] =
        traction_cmd_gv_return ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_LK_BP_INTERLOCK_OK] =
        (brakepipe->getPressure() > 0.30) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_LK_EPK_INTERLOCK_OK] =
        epk->isKeyOn() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_LK_REVERS_INTERLOCK_OK] =
        (tractionDirection() != 0) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TRACTION_PROTECTION_RESERVED] = 0.0f;
}
