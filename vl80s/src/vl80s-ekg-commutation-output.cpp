#include "vl80s.h"

#include "vl80-ekg-8zh.h"
#include "vl80-smoothing-reactor.h"
#include "vl80-trac-transformer.h"
#include "vl80-transition-reactor.h"

#include <vl80-out-signals.h>

void VL80s::stepEKGCommutationOutput()
{
    // 34 отдельных силовых контактора ЭКГ-8Ж.
    for (size_t i = 0;
         i < VL80EKG8Zh::CONTACTS_NUM;
         ++i)
    {
        analogSignal[
            OUT_VL80_EKG_CONTACT_A + i] =
            main_controller
                ->getContactState(i)
            ? 1.0f
            : 0.0f;
    }

    analogSignal[OUT_VL80_EKG_WINDING_MODE] =
        static_cast<float>(
            main_controller->getWindingMode());

    analogSignal[OUT_VL80_EKG_COMMUTATION_PHASE] =
        static_cast<float>(
            main_controller->getCommutationPhase());

    analogSignal[OUT_VL80_EKG_OPENED_ARC_CONTACT] =
        static_cast<float>(
            main_controller->getOpenedArcContact());

    analogSignal[OUT_VL80_EKG_NOMINAL_LEFT_V] =
        static_cast<float>(
            main_controller
                ->getNominalBranchVoltageLeft());

    analogSignal[OUT_VL80_EKG_NOMINAL_RIGHT_V] =
        static_cast<float>(
            main_controller
                ->getNominalBranchVoltageRight());

    analogSignal[OUT_VL80_EKG_CLOSED_CONTACTS] =
        static_cast<float>(
            main_controller
                ->getClosedContactCount());

    analogSignal[OUT_VL80_PRA55_MODE] =
        static_cast<float>(
            transition_reactor[VU1]->getMode());

    analogSignal[OUT_VL80_PRA56_MODE] =
        static_cast<float>(
            transition_reactor[VU2]->getMode());

    analogSignal[OUT_VL80_PRA55_CIRC_CURRENT_A] =
        static_cast<float>(
            transition_reactor[VU1]
                ->getCirculatingCurrent());

    analogSignal[OUT_VL80_PRA56_CIRC_CURRENT_A] =
        static_cast<float>(
            transition_reactor[VU2]
                ->getCirculatingCurrent());

    analogSignal[OUT_VL80_PRA55_VDROP_V] =
        static_cast<float>(
            transition_reactor[VU1]
                ->getVoltageDrop());

    analogSignal[OUT_VL80_PRA56_VDROP_V] =
        static_cast<float>(
            transition_reactor[VU2]
                ->getVoltageDrop());

    analogSignal[OUT_VL80_PRA55_LOSS_W] =
        static_cast<float>(
            transition_reactor[VU1]
                ->getLossPower());

    analogSignal[OUT_VL80_PRA56_LOSS_W] =
        static_cast<float>(
            transition_reactor[VU2]
                ->getLossPower());

    analogSignal[OUT_VL80_RS55_CURRENT_A] =
        static_cast<float>(
            smoothing_reactor[VU1]
                ->getCurrent());

    analogSignal[OUT_VL80_RS56_CURRENT_A] =
        static_cast<float>(
            smoothing_reactor[VU2]
                ->getCurrent());

    analogSignal[OUT_VL80_RS55_L_MH] =
        static_cast<float>(
            smoothing_reactor[VU1]
                ->getInductance() * 1000.0);

    analogSignal[OUT_VL80_RS56_L_MH] =
        static_cast<float>(
            smoothing_reactor[VU2]
                ->getInductance() * 1000.0);

    analogSignal[OUT_VL80_RS55_VDROP_V] =
        static_cast<float>(
            smoothing_reactor[VU1]
                ->getVoltageDrop());

    analogSignal[OUT_VL80_RS56_VDROP_V] =
        static_cast<float>(
            smoothing_reactor[VU2]
                ->getVoltageDrop());

    analogSignal[OUT_VL80_RS55_COPPER_LOSS_W] =
        static_cast<float>(
            smoothing_reactor[VU1]
                ->getCopperLoss());

    analogSignal[OUT_VL80_RS56_COPPER_LOSS_W] =
        static_cast<float>(
            smoothing_reactor[VU2]
                ->getCopperLoss());

    analogSignal[OUT_VL80_TRACTION_BUS61_V] =
        static_cast<float>(
            traction_bus_voltage[VU1]);

    analogSignal[OUT_VL80_TRACTION_BUS62_V] =
        static_cast<float>(
            traction_bus_voltage[VU2]);

    analogSignal[OUT_VL80_TRANSFORMER_SECTION_V] =
        static_cast<float>(
            traction_transformer
                ->getSectionVoltage());

    analogSignal[OUT_VL80_EKG_COMMUTATION_RESERVED] = 0.0f;
}
