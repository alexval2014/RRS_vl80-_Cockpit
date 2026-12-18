#include "vl80s.h"

#include "vl80-brake-interaction.h"

#include <automatic-train-stop.h>
#include <vl80-out-signals.h>

void VL80s::stepBrakeInteractionOutput()
{
    analogSignal[OUT_VL80_COORD_KEB_ENERGIZED] =
        brake_interaction->isKEBEnergized() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_EPV1_ENERGIZED] =
        brake_interaction->isEPV1Energized() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_SUBSTITUTION_LATCHED] =
        brake_interaction->isSubstitutionLatched() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_SUBSTITUTION_TARGET_MPA] =
        static_cast<float>(
            brake_interaction->getSubstitutionTargetPressure());

    analogSignal[OUT_VL80_COORD_IMPULSE_LINE_MPA] =
        static_cast<float>(
            impulse_line->getPressure());

    analogSignal[OUT_VL80_COORD_BC_LINE_MPA] =
        static_cast<float>(
            bc_line->getInputPressure());

    analogSignal[OUT_VL80_COORD_BP_MPA] =
        static_cast<float>(
            brakepipe->getPressure());

    analogSignal[OUT_VL80_COORD_VUP1_CLOSED] =
        brake_interaction->isVUP1Closed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_VUP2_CLOSED] =
        brake_interaction->isVUP2Closed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_VUP1_TRIP] =
        brake_interaction->isVUP1Closed() ? 0.0f : 1.0f;

    analogSignal[OUT_VL80_COORD_VUP2_TRIP] =
        brake_interaction->isVUP2Closed() ? 0.0f : 1.0f;

    analogSignal[OUT_VL80_COORD_RT_PNEUMO_INTERLOCK_OK] =
        brake_interaction->isRheostaticPneumaticInterlockOK()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_AIR_DIST_BLOCKED] =
        brake_interaction->isAirDistributorBlocked()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_SERVICE_TRAIN_BRAKE_WITH_RT] =
        (brake_crane->isBrake() &&
         brake_interaction->isKEBEnergized())
        ? 1.0f : 0.0f;

    const bool emergency =
        (brake_crane->getHandlePosition() >= 6.0) ||
        epk->getEmergencyBrakeContact();

    analogSignal[OUT_VL80_COORD_EMERGENCY_REQUEST] =
        emergency ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_ELECTRICAL_SUB_REQUEST] =
        pneumatic_substitution_request
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_EPV1_FILL_FLOW] =
        static_cast<float>(
            brake_interaction->getLastFillFlow());

    analogSignal[OUT_VL80_COORD_KEB_VENT_FLOW] =
        static_cast<float>(
            brake_interaction->getLastVentFlow());

    analogSignal[OUT_VL80_COORD_RECOVERY_ARMED] =
        brake_interaction->isRecoveryArmed()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_RT_REAPPLY_ALLOWED] =
        brake_interaction->isReapplyAllowed()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_BRAKE_CRANE_POSITION] =
        static_cast<float>(
            brake_crane->getHandlePosition());

    analogSignal[OUT_VL80_COORD_LOCO_CRANE_POSITION] =
        static_cast<float>(
            loco_crane->getHandlePosition());

    analogSignal[OUT_VL80_COORD_AUTO_BRAKE_ACTIVE] =
        brake_crane->isBrake() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_LOCAL_BRAKE_ABOVE_VUP2] =
        (bc_line->getInputPressure() >= 0.140)
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_DISABLE_REASON_MASK] =
        static_cast<float>(
            brake_interaction->getDisableReasonMask());

    int mode = 0;

    if (brake_interaction->isSubstitutionLatched())
        mode = 4; // автоматическое замещение
    else if (!brake_interaction->isVUP1Closed())
        mode = 5; // автоматический пневмотормоз / низкая ТМ
    else if (!brake_interaction->isVUP2Closed())
        mode = 3; // КВТ превысил порог ВУП2
    else if (rheostatic_mode_active &&
             brake_crane->isBrake())
        mode = 2; // РТ + служебное торможение состава
    else if (rheostatic_mode_active)
        mode = 1; // чистое РТ

    analogSignal[OUT_VL80_COORD_MODE] =
        static_cast<float>(mode);

    analogSignal[OUT_VL80_COORD_ORIGINAL_SUB_REQUEST] =
        pneumatic_substitution_request ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COORD_RESERVED_837] = 0.0f;

    analogSignal[OUT_VL80_COORD_RESERVED_838] = 0.0f;

    analogSignal[OUT_VL80_COORD_RESERVED_839] = 0.0f;
}
