#include "vl80s.h"

#include "dc-motor.h"
#include "vl80-brake-resistor.h"
#include "vl80-brake-switch.h"
#include "vl80-burt125.h"
#include "vl80-line-contactor.h"
#include "vl80-vuv60.h"

#include <vl80-out-signals.h>

#include <cmath>

void VL80s::stepRheostaticBrakeOutput()
{
    analogSignal[OUT_VL80_RT_MODE_ACTIVE] =
        rheostatic_mode_active ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_BRAKE_POSITION] =
        static_cast<float>(
            brake_cmd_position);

    analogSignal[OUT_VL80_RT_T_LEVEL] =
        static_cast<float>(
            brake_cmd_t_level);

    analogSignal[OUT_VL80_RT_BZTS_POSITION] =
        static_cast<float>(
            brake_cmd_force_selector);

    analogSignal[OUT_VL80_RT_BZTS_FORCE_TF] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getSelectedForceTf()
            : 0.0);

    analogSignal[OUT_VL80_RT_TARGET_SPEED_KMH] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getTargetSpeedKmh()
            : 0.0);

    analogSignal[OUT_VL80_RT_ACTUAL_SPEED_KMH] =
        static_cast<float>(
            brake_speed_kmh);

    analogSignal[OUT_VL80_RT_REQUESTED_FORCE_N] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getRequestedForceN()
            : 0.0);

    analogSignal[OUT_VL80_RT_SECTION_FORCE_N] =
        static_cast<float>(
            brake_force_section_n);

    analogSignal[OUT_VL80_RT_TOTAL_FORCE_EST_N] =
        static_cast<float>(
            brake_force_est_total_n);

    analogSignal[OUT_VL80_RT_VUV_CONTROL] =
        static_cast<float>(
            brake_vuv_control);

    analogSignal[OUT_VL80_RT_VUV_OUTPUT_V] =
        static_cast<float>(
            (vuv60 != nullptr)
            ? vuv60->getOutputVoltage()
            : 0.0);

    analogSignal[OUT_VL80_RT_FIELD_CURRENT_A] =
        static_cast<float>(
            brake_field_current);

    analogSignal[OUT_VL80_RT_FIELD_LIMIT_A] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getFieldCurrentLimit()
            : 1100.0);

    analogSignal[OUT_VL80_RT_ARMATURE_LIMIT_A] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getArmatureCurrentLimit()
            : 830.0);

    analogSignal[OUT_VL80_RT_SWITCH49] =
        brake_switch->isBrakePosition()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_SWITCH50] =
        brake_switch->isBrakePosition()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_CONTACTOR46] =
        excitation_contactor[0]->getState()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_CONTACTOR47] =
        excitation_contactor[1]->getState()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_LOW_SPEED_SHUNT] =
        brake_low_speed_shunt ? 1.0f : 0.0f;

    for (size_t i = 0; i < 4; ++i)
    {
        analogSignal[
            OUT_VL80_RT_CONTACTOR31 + i] =
            low_speed_contactor[i]
            ? 1.0f : 0.0f;

        analogSignal[
            OUT_VL80_RT_R11_OHM + i] =
            static_cast<float>(
                brake_resistor[i]
                    ->getResistance());

        analogSignal[
            OUT_VL80_RT_R11_POWER_W + i] =
            static_cast<float>(
                brake_resistor[i]
                    ->getPower());

        analogSignal[
            OUT_VL80_RT_IA1_A + i] =
            static_cast<float>(
                std::abs(
                    traction_motor[i]
                        ->getAncorCurrent()));

        analogSignal[
            OUT_VL80_RT_MOTOR1_BRAKE_TORQUE_NM + i] =
            static_cast<float>(
                std::abs(
                    traction_motor[i]
                        ->getTorque()));

        analogSignal[
            OUT_VL80_RT_QA1_NM + i] =
            static_cast<float>(
                Q_a[i + 1]);

        analogSignal[
            OUT_VL80_RT_RPT1_TRIP + i] =
            rpt_trip[i]
            ? 1.0f : 0.0f;
    }

    analogSignal[OUT_VL80_RT_RTV2_TRIP] =
        rtv2_trip ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_RTV1_TRIP] =
        rtv1_trip ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_ANY_PROTECTION_TRIP] =
        rt_protection_trip ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_PNEUMATIC_SUBSTITUTION_REQUEST] =
        pneumatic_substitution_request
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_PAIR_SME_VALID] =
        brake_cmd_valid ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_PAIR_FIELD_CURRENT_A] =
        static_cast<float>(
            brake_cmd_field_current);

    analogSignal[OUT_VL80_RT_PAIR_EXCITATION_CONTACTORS] =
        brake_cmd_excitation_contactors
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_PAIR_ROLE] =
        static_cast<float>(
            brake_pair_role);

    analogSignal[OUT_VL80_RT_LOW_SPEED_TIMER_S] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getLowSpeedTimer()
            : 0.0);

    analogSignal[OUT_VL80_RT_RESISTOR_LOW_STATE] =
        brake_low_speed_shunt
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_PT_RAMP] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getPTRamp()
            : 0.0);

    analogSignal[OUT_VL80_RT_FORCE_ERROR_N] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getForceErrorN()
            : 0.0);

    analogSignal[OUT_VL80_RT_SPEED_ERROR_KMH] =
        static_cast<float>(
            (burt != nullptr)
            ? burt->getSpeedErrorKmh()
            : 0.0);

    analogSignal[OUT_VL80_RT_ARMATURE_LIMIT_ACTIVE] =
        (burt != nullptr &&
         burt->isArmatureLimitActive())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_FIELD_LIMIT_ACTIVE] =
        (burt != nullptr &&
         burt->isFieldLimitActive())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_HIGH_SPEED_LIMIT_ACTIVE] =
        (burt != nullptr &&
         burt->isHighSpeedCommutationLimitActive())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_AVAILABLE] =
        rheostatic_brake_available
        ? 1.0f : 0.0f;

    bool all_lk = true;
    for (auto *lk : line_contactor)
        all_lk = all_lk && lk->getState();

    analogSignal[OUT_VL80_RT_ALL_LK_CLOSED] =
        all_lk ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_SWITCH_TRANSITION] =
        brake_switch->isTransition()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_RT_REMOTE_FORCE_N] =
        static_cast<float>(brake_remote_force_n);

    analogSignal[OUT_VL80_RT_REMOTE_MAX_IA_A] =
        static_cast<float>(brake_remote_max_ia);

    analogSignal[OUT_VL80_RT_REMOTE_PROTECTION_TRIP] =
        brake_remote_protection_trip ? 1.0f : 0.0f;
}
