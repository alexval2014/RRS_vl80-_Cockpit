#include "vl80s.h"
#include "vl80-fault-model.h"
#include "vl80-protection-unit.h"
#include <vl80-out-signals.h>

void VL80s::stepFaultOutput()
{
    analogSignal[OUT_VL80_FAULT_WORD0] =
        static_cast<float>(fault_model->getFaultWord(0));
    analogSignal[OUT_VL80_FAULT_WORD1] =
        static_cast<float>(fault_model->getFaultWord(1));
    analogSignal[OUT_VL80_FAULT_WORD2] =
        static_cast<float>(fault_model->getFaultWord(2));
    analogSignal[OUT_VL80_FAULT_WORD3] =
        static_cast<float>(fault_model->getFaultWord(3));

    analogSignal[OUT_VL80_FAULT_ACTIVE_COUNT] =
        static_cast<float>(fault_model->getActiveFaultCount());
    analogSignal[OUT_VL80_FAULT_ANY] =
        fault_model->isAnyFault() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_FAULT_TRACTION_DEGRADED] =
        fault_model->isTractionDegraded() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_FAULT_RT_DEGRADED] =
        fault_model->isRheostaticBrakeDegraded() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_FAULT_COOLING_DEGRADED] =
        fault_model->isCoolingFault() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_FAULT_WELDED_CONTACTOR] =
        fault_model->hasWeldedPowerContactor() ? 1.0f : 0.0f;

    for (size_t i = 0;
         i < static_cast<size_t>(VL80FaultModel::FAULTS_NUM);
         ++i)
    {
        analogSignal[OUT_VL80_FAULT_6801 + i] =
            fault_model->isFault(
                static_cast<VL80FaultModel::Fault>(i))
            ? 1.0f : 0.0f;
    }

    analogSignal[OUT_VL80_FAULT_EKG204_TIMER_S] =
        static_cast<float>(
            fault_model->getEKGTransitionTime());

    analogSignal[OUT_VL80_FAULT_EKG204_TRIP] =
        traction_protection->isEKG204Trip()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_FAULT_AUX113_TRIP] =
        traction_protection->isAux113Trip()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_FAULT_AUX_GROUND_WARNING] =
        fault_model->isAuxGroundDetected()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_FAULT_GROUND_ACTIVE] =
        fault_model->isGroundFaultDetected()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_FAULT_BRD61_CAUSE_A] =
        static_cast<float>(
            fault_model->getBRDDifferentialCurrent(VU1));

    analogSignal[OUT_VL80_FAULT_BRD62_CAUSE_A] =
        static_cast<float>(
            fault_model->getBRDDifferentialCurrent(VU2));

    analogSignal[OUT_VL80_FAULT_PRIMARY_SHORT_FLOOR_A] =
        static_cast<float>(
            fault_model->getPrimaryCurrentFloorA());

    analogSignal[OUT_VL80_FAULT_EKG_TRANSITION_ACTIVE] =
        fault_model->isEKGTransitionActive()
        ? 1.0f : 0.0f;
}
