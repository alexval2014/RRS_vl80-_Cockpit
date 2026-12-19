#include "vl80s.h"

#include "dc-motor.h"
#include "vl80-ekg-8zh.h"
#include "vl80-line-contactor.h"
#include "vl80-rectifier.h"
#include "vl80-trac-transformer.h"

#include <vl80-out-signals.h>
#include <protective-device.h>

void VL80s::stepTractionOutput()
{
    analogSignal[OUT_VL80_LINE_VOLTAGE_V] =
        static_cast<float>(pantograph->getVoltage());

    analogSignal[OUT_VL80_MAIN_SWITCH_STATE] =
        main_switch->getState() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_MAIN_SWITCH_KNIFE_POS] =
        static_cast<float>(main_switch->getKnifePos());

    analogSignal[OUT_VL80_MAIN_SWITCH_OUTPUT_V] =
        static_cast<float>(main_switch->getU_out());

    analogSignal[OUT_VL80_OWN_NEEDS_VOLTAGE_V] =
        static_cast<float>(
            traction_transformer->getOwnNeedsVoltage());

    analogSignal[OUT_VL80_EKG_MECH_POSITION] =
        static_cast<float>(
            main_controller->getMechanicalPosition());

    analogSignal[OUT_VL80_EKG_ELECTRICAL_POSITION] =
        static_cast<float>(
            main_controller->getElectricalPosition());

    analogSignal[OUT_VL80_EKG_TRANSITION] =
        main_controller->isTransitionPosition() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_EKG_RUNNING_POSITION] =
        main_controller->isRunningPosition() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_EKG_SELSYN_REL] =
        main_controller->getSelsynPosition();

    analogSignal[OUT_VL80_TRANSFORMER_TRACTION1_V] =
        static_cast<float>(
            traction_transformer->getTractionVoltage1());

    analogSignal[OUT_VL80_TRANSFORMER_TRACTION2_V] =
        static_cast<float>(
            traction_transformer->getTractionVoltage2());

    analogSignal[OUT_VL80_VU61_OUTPUT_V] =
        static_cast<float>(
            traction_rectifier[VU1]->getOutputVoltage());

    analogSignal[OUT_VL80_VU62_OUTPUT_V] =
        static_cast<float>(
            traction_rectifier[VU2]->getOutputVoltage());

    analogSignal[OUT_VL80_VU61_CURRENT_A] =
        static_cast<float>(
            traction_motor[TED1]->getAncorCurrent() +
            traction_motor[TED2]->getAncorCurrent());

    analogSignal[OUT_VL80_VU62_CURRENT_A] =
        static_cast<float>(
            traction_motor[TED3]->getAncorCurrent() +
            traction_motor[TED4]->getAncorCurrent());

    for (size_t i = 0; i < line_contactor.size(); ++i)
        analogSignal[OUT_VL80_LK51_STATE + i] =
            line_contactor[i]->getState() ? 1.0f : 0.0f;

    for (size_t i = 0; i < traction_motor.size(); ++i)
    {
        analogSignal[OUT_VL80_TED1_CURRENT_A + i] =
            static_cast<float>(
                traction_motor[i]->getAncorCurrent());

        analogSignal[OUT_VL80_TED1_TORQUE_NM + i] =
            static_cast<float>(
                traction_motor[i]->getTorque());
    }

    analogSignal[OUT_VL80_TRACTION_DIRECTION] =
        static_cast<float>(tractionDirection());

    analogSignal[OUT_VL80_FIELD_BETA] =
        static_cast<float>(tractionFieldBeta());

    double wheel_torque_sum = 0.0;
    for (size_t i = 0; i < traction_motor.size(); ++i)
        wheel_torque_sum += Q_a[i + 1];

    analogSignal[OUT_VL80_TOTAL_WHEEL_TORQUE_NM] =
        static_cast<float>(wheel_torque_sum);
}
