#include "vl80s.h"

#include "dc-motor.h"
#include "vl80-brake-resistor.h"
#include "vl80-brake-interaction.h"
#include "vl80-rt-substitution-request.h"
#include "vl80-fault-model.h"
#include "vl80-brake-switch.h"
#include "vl80-burt125.h"
#include "vl80-ekg-8zh.h"
#include "vl80-line-contactor.h"
#include "vl80-protection-unit.h"
#include "vl80-vuv60.h"
#include "vl80-sme-signals.h"

#include <automatic-train-stop.h>
#include <physics.h>
#include <protective-device.h>

#include <algorithm>
#include <cmath>

namespace
{
constexpr double VL80S_GEAR_RATIO = 88.0 / 21.0;

constexpr double RPT_TRIP_CURRENT = 900.0;
constexpr double RTV2_TRIP_CURRENT = 1250.0;
constexpr double RTV1_TRIP_CURRENT = 1500.0;

constexpr double VUV_NOMINAL_RMS = 175.0;
constexpr double NOMINAL_LINE_VOLTAGE = 25000.0;
}

double VL80s::getRheostaticBrakeSpeedKmh() const
{
    return
        std::abs(velocity) *
        Physics::kmh;
}

double VL80s::calculateSectionRheostaticBrakeForceN() const
{
    double force = 0.0;

    for (size_t i = 0;
         i < traction_motor.size();
         ++i)
    {
        const double radius =
            (i < rk.size())
            ? rk[i]
            : 0.0;

        if (radius > 1.0e-6)
        {
            force +=
                std::abs(Q_a[i + 1]) /
                radius;
        }
    }

    return force;
}

void VL80s::setTractionMotorsRheostaticMode(bool enabled)
{
    if (rheostatic_motor_mode == enabled)
        return;

    rheostatic_motor_mode = enabled;

    for (auto *motor : traction_motor)
    {
        if (enabled)
        {
            motor->setFieldMode(
                DCMotor::INDEPENDENT);

            motor->setDirection(1);
        }
        else
        {
            motor->disableExternalFieldCurrent();
            motor->setExternalAncorResistance(0.0);
            motor->setFieldVoltage(0.0);
            motor->setAncorVoltage(0.0);

            motor->setFieldMode(
                DCMotor::SERIES);
        }
    }
}

void VL80s::resetRheostaticProtectionIfAllowed()
{
    if ((brake_cmd_position == BRAKE_POS_0) ||
        traction_cmd_gv_return)
    {
        rpt_trip.fill(false);
        rtv2_trip = false;
        rtv1_trip = false;
        rt_protection_trip = false;
        pneumatic_substitution_request = brake_rt_lost_demand;
    }
}

bool VL80s::stepRheostaticBrake(const double &t,
                                const double &dt)
{
    const bool brake_requested =
        brake_cmd_valid &&
        (brake_cmd_position != BRAKE_POS_0);

    // Loss of electrical permission must not erase the driver's demand.
    const bool pair_connected_now = sme_bwd->isConnected() &&
        sme_bwd->getSignal(SME_RT_PAIR_PORT) == 1.0;
    const bool local_rt_source = brake_pair_role == 1 && km->isReversHandle();
    const bool pair_permission_now = pair_connected_now &&
        (local_rt_source ? brake_rt_ack_valid && epk->isKeyOn() :
         brake_pair_role == 2 && !km->isReversHandle() &&
         sme_bwd->getSignal(SME_BRAKE_CMD_TTL) == 1.0);
    // Этап 6.6: ВУП1 / ВУП2 / КЭБ / ЭПВ1.
    const bool emergency_brake_request =
        (brake_crane->getHandlePosition() >= 6.0) ||
        epk->getEmergencyBrakeContact();

    brake_interaction->setBrakePipePressure(brakepipe->getPressure());
    brake_interaction->setBrakeCylinderPressure(bc_line->getInputPressure());
    // Clear the electrical request on explicit release even if the power
    // circuit has already returned to traction. The pneumatic latch owns
    // recovery and still checks pressure and emergency conditions.
    pneumatic_substitution_request = vl80_brake::substitutionBeforePowerStep(
        pneumatic_substitution_request, brake_requested,
        brake_cmd_position >= BRAKE_POS_PT, pair_permission_now,
        brake_cmd_valid && brake_cmd_position == BRAKE_POS_0,
        brake_rt_lost_demand);
    brake_interaction->setRheostaticRequested(brake_requested || brake_rt_lost_demand);
    brake_interaction->setRheostaticActive(rheostatic_mode_active);
    brake_interaction->setElectricalSubstitutionRequest(pneumatic_substitution_request);
    brake_interaction->setEmergencyRequest(emergency_brake_request);
    brake_interaction->setBrakeCommandZero(!brake_requested && !brake_rt_lost_demand);
    brake_interaction->evaluate();

    // Теневая диагностика: физические признаки отдельно от прежней
    // защёлки. Сроки НЕ назначены; никакой обратной связи в управление.
    const auto shadow_snapshot = [&]() {
        vl80_brake::RtShadowSnapshot s;
        using vl80_brake::RtSource;
        s.source = brake_pair_role == 1 ? RtSource::Master :
                   brake_pair_role == 2 ? RtSource::Follower : RtSource::None;
        s.session = brake_rt_observed_session;
        s.command_valid = brake_cmd_valid;
        s.position = brake_cmd_position;
        s.pair_present = sme_bwd->isConnected() &&
            sme_bwd->getSignal(SME_RT_PAIR_PORT) == 1.0;
        s.source_permitted = s.source == RtSource::Master ? km->isReversHandle() :
            s.source == RtSource::Follower && !km->isReversHandle() &&
            s.pair_present && sme_bwd->getSignal(SME_BRAKE_CMD_TTL) == 1.0;
        s.actual_ack = s.source == RtSource::Master ?
            s.pair_present && brake_rt_ack_valid &&
            sme_bwd->getSignal(SME_RT_PAIR_ACK) == 1.0 &&
            sme_bwd->getSignal(SME_RT_ACK_SESSION) == double(s.session) :
            s.source == RtSource::Follower && s.source_permitted && brake_cmd_valid;
        s.master_key = epk->isKeyOn();
        s.lost_demand = brake_rt_lost_demand;
        s.emergency = emergency_brake_request;
        s.gv_on = main_switch->getState();
        s.vup1_closed = brake_interaction->isVUP1Closed();
        s.vup2_closed = brake_interaction->isVUP2Closed();
        s.protection_trip = rt_protection_trip || brake_remote_protection_trip;
        s.aux_permitted = brakepipe->getPressure() > 0.28 &&
            (oil_pump_command || low_oil_temp_bypass) &&
            fan_command[FAN3_IDX] && fan_command[FAN4_IDX] &&
            (s.source != RtSource::Master || fan_command[FAN2_IDX]);
        s.ekg_zero = main_controller->isZeroPosition();
        s.switch_brake = brake_switch->isBrakePosition();
        s.excitation_closed = s.source == RtSource::Master ?
            excitation_contactor[0]->getState() && excitation_contactor[1]->getState() :
            brake_cmd_excitation_contactors;
        s.brake_motor_mode = rheostatic_motor_mode;
        s.all_lk_closed = true;
        for (auto *lk : line_contactor) {
            s.all_lk_closed = s.all_lk_closed && lk->getState();
            s.apparatus_fault = s.apparatus_fault ||
                lk->getFaultMode() != VL80LineContactor::FAULT_NORMAL;
        }
        if (s.source == RtSource::Master)
            for (auto *k : excitation_contactor)
                s.apparatus_fault = s.apparatus_fault ||
                    k->getFaultMode() != VL80LineContactor::FAULT_NORMAL;
        s.legacy_request = pneumatic_substitution_request;
        s.legacy_latch = brake_interaction->isSubstitutionLatched();
        s.gv_return = traction_cmd_gv_return;
        return s;
    };
    // До сброса защит; на всех выходах — повторный снимок.
    brake_rt_shadow.beginStep(shadow_snapshot());

    const bool owns_power_circuit =
        brake_requested ||
        !brake_switch->isTractionPosition() ||
        rheostatic_motor_mode;

    if (!owns_power_circuit) {
        brake_rt_shadow.endStep(shadow_snapshot());
        return false;
    }

    resetRheostaticProtectionIfAllowed();

    // ----------------------------------------------------------
    // ГВ должен оставаться включённым:
    // ВУВ-60 получает питание от вторичной обмотки трансформатора.
    // РТВ1 при аварии дополнительно разрывает удержание ГВ.
    // ----------------------------------------------------------
    updateTractionProtectionInputs(
        traction_cmd_gv_return);

    gv_protection_chain_ok =
        traction_protection->isProtectionChainOk() &&
        !rtv1_trip;

    main_switch->setU_in(
        pantograph->getVoltage());

    main_switch->setState(
        traction_cmd_gv_state &&
        !fault_model->isGVFailedToClose());

    main_switch->setReturn(
        traction_cmd_gv_return);

    main_switch->setHoldingCoilState(
        traction_cmd_gv_state &&
        traction_cmd_enable &&
        gv_protection_chain_ok);

    main_switch->step(t, dt);

    // ----------------------------------------------------------
    // ЭКГ обязан вернуться в 0 перед переключением 49/50.
    // ----------------------------------------------------------
    main_controller->enable(
        traction_cmd_enable &&
        main_switch->getState());

    main_controller->setKMMainPosition(POS_0);
    main_controller->step(t, dt);

    // До завершения переключения 49/50 все ЛК51..54 должны быть OFF.
    const bool switch_already_brake =
        brake_switch->isBrakePosition();

    if (!switch_already_brake ||
        !brake_requested)
    {
        for (auto *lk : line_contactor)
        {
            lk->setCommand(false, true);
            lk->step(t, dt);
        }
    }

    bool all_lk_off = true;
    for (auto *lk : line_contactor)
        all_lk_off =
            all_lk_off &&
            !lk->getState();

    const bool power_circuit_deenergized =
        all_lk_off &&
        main_controller->isZeroPosition();

    brake_switch->requestBrake(
        brake_requested);

    brake_switch->setPowerCircuitDeenergized(
        power_circuit_deenergized);

    brake_switch->step(t, dt);

    // ----------------------------------------------------------
    // Возврат в тягу.
    // ----------------------------------------------------------
    if (!brake_requested)
    {
        for (auto *k : excitation_contactor)
        {
            k->setCommand(false, true);
            k->step(t, dt);
        }

        vuv60->setEnabled(false);
        vuv60->setControl(0.0);
        vuv60->step(t, dt);

        for (size_t i = 0;
             i < traction_motor.size();
             ++i)
        {
            traction_motor[i]->setExternalFieldCurrent(
                0.0,
                true);

            traction_motor[i]->setExternalAncorResistance(
                1.0e6);

            traction_motor[i]->setAncorVoltage(0.0);
            traction_motor[i]->setAncorOmega(
                VL80S_GEAR_RATIO *
                wheel_omega[i]);

            traction_motor[i]->step(t, dt);

            Q_a[i + 1] = 0.0;
        }

        if (brake_switch->isTractionPosition())
        {
            setTractionMotorsRheostaticMode(false);
            rheostatic_mode_active = false;
        }

        brake_rt_shadow.endStep(shadow_snapshot());
        return true;
    }

    // Пока 49/50 ещё переключаются, силовая цепь остаётся обесточенной.
    if (!brake_switch->isBrakePosition())
    {
        setTractionMotorsRheostaticMode(false);

        for (size_t i = 0;
             i < traction_motor.size();
             ++i)
        {
            Q_a[i + 1] = 0.0;
        }

        brake_rt_shadow.endStep(shadow_snapshot());
        return true;
    }

    rheostatic_mode_active = true;
    setTractionMotorsRheostaticMode(true);

    brake_speed_kmh =
        getRheostaticBrakeSpeedKmh();

    brake_force_section_n =
        calculateSectionRheostaticBrakeForceN();

    brake_force_est_total_n =
        brake_force_section_n +
        brake_remote_force_n;

    double max_ia =
        brake_remote_max_ia;

    for (auto *motor : traction_motor)
    {
        max_ia =
            std::max(
                max_ia,
                std::abs(
                    motor->getAncorCurrent()));
    }

    const bool local_master =
        brake_pair_role == 1 && km->isReversHandle();

    const bool paired_section_connected =
        sme_bwd->isConnected() &&
        sme_bwd->getSignal(SME_RT_PAIR_PORT) == 1.0;
    const bool pair_acknowledged = paired_section_connected &&
        brake_rt_ack_valid &&
        sme_bwd->getSignal(SME_RT_PAIR_ACK) == 1.0 &&
        sme_bwd->getSignal(SME_RT_ACK_SESSION) == double(brake_rt_session);
    // Independent RT permission; do not require a second active EPK key.
    const bool rt_permission = !emergency_brake_request &&
        (local_master ? epk->isKeyOn() && pair_acknowledged :
         brake_pair_role == 2 && !km->isReversHandle() &&
         paired_section_connected &&
         sme_bwd->getSignal(SME_BRAKE_CMD_TTL) == 1.0);

    rheostatic_brake_available =
        brake_cmd_valid &&
        main_switch->getState() &&
        brake_interaction->isRheostaticPneumaticInterlockOK() &&
        rt_permission;

    // ----------------------------------------------------------
    // РПТ1..РПТ4 / РТВ2 / РТВ1.
    // ----------------------------------------------------------
    for (size_t i = 0;
         i < traction_motor.size();
         ++i)
    {
        if (std::abs(
                traction_motor[i]
                    ->getAncorCurrent()) >=
            RPT_TRIP_CURRENT)
        {
            rpt_trip[i] = true;
        }
    }

    const double field_before =
        local_master
        ? vuv60->getFieldCurrent()
        : brake_cmd_field_current;

    if (field_before >= RTV2_TRIP_CURRENT)
        rtv2_trip = true;

    if (field_before >= RTV1_TRIP_CURRENT)
        rtv1_trip = true;

    rt_protection_trip =
        rtv2_trip ||
        rtv1_trip ||
        rpt_trip[0] ||
        rpt_trip[1] ||
        rpt_trip[2] ||
        rpt_trip[3];

    // ----------------------------------------------------------
    // Контакторы возбуждения 46/47.
    // Они физически находятся на ведущей секции пары.
    // ----------------------------------------------------------
    const bool excitation_bp_ok =
        brakepipe->getPressure() > 0.28;

    const bool excitation_chain_request =
        local_master &&
        rheostatic_brake_available &&
        (brake_cmd_position >= BRAKE_POS_P) &&
        excitation_bp_ok &&
        fan_command[FAN2_IDX] &&
        !rpt_trip[0] &&
        !rpt_trip[1] &&
        !rpt_trip[2] &&
        !rpt_trip[3] &&
        !rtv2_trip &&
        !rtv1_trip &&
        !brake_remote_protection_trip;

    for (auto *k : excitation_contactor)
    {
        k->setCommand(
            excitation_chain_request,
            true);

        k->step(t, dt);
    }

    const bool local_excitation_contactors =
        excitation_contactor[0]->getState() &&
        excitation_contactor[1]->getState();

    const bool pair_excitation_contactors =
        local_master
        ? local_excitation_contactors
        : brake_cmd_excitation_contactors;

    // ----------------------------------------------------------
    // БУРТ + ВУВ только на ведущей секции.
    // Положение П: ВУВ заблокирован самим BURT.
    // ----------------------------------------------------------
    if (local_master)
    {
        burt->setEnabled(
            rheostatic_brake_available &&
            pair_excitation_contactors);

        burt->setBrakePosition(
            brake_cmd_position);

        burt->setBrakeTLevel(
            brake_cmd_t_level);

        burt->setForceSelector(
            brake_cmd_force_selector);

        burt->setSpeedKmh(
            brake_speed_kmh);

        burt->setActualBrakeForceN(
            brake_force_est_total_n);

        burt->setMaxArmatureCurrent(
            max_ia);

        burt->setFieldCurrent(
            vuv60->getFieldCurrent());

        burt->step(t, dt);

        const double k_line =
            (NOMINAL_LINE_VOLTAGE > 0.0)
            ? std::abs(
                  main_switch->getU_out()) /
              NOMINAL_LINE_VOLTAGE
            : 0.0;

        vuv60->setInputVoltageRMS(
            VUV_NOMINAL_RMS *
            k_line);

        vuv60->setEnabled(
            pair_excitation_contactors);

        vuv60->setControl(
            burt->getVUVControl());

        vuv60->step(t, dt);

        brake_field_current =
            vuv60->getFieldCurrent();

        brake_vuv_control =
            burt->getVUVControl();

        brake_low_speed_shunt =
            burt->isLowSpeedShuntRequested();
    }
    else
    {
        // Вторая секция получает общий ток последовательной
        // цепи возбуждения от ведущей секции по СМЕ.
        brake_field_current =
            std::max(
                0.0,
                brake_cmd_field_current);

        brake_vuv_control =
            std::clamp(
                brake_cmd_vuv_control,
                0.0,
                1.0);

        brake_low_speed_shunt =
            brake_cmd_low_speed_shunt;

        vuv60->setEnabled(false);
        vuv60->setControl(0.0);
        vuv60->step(t, dt);
    }

    for (size_t i = 0; i < low_speed_contactor.size(); ++i)
    {
        low_speed_contactor[i] =
            fault_model->applyLowSpeedContactorFault(
                i,
                brake_low_speed_shunt);
    }

    // ----------------------------------------------------------
    // ЛК51..54 в тормозном режиме.
    // ----------------------------------------------------------
    const bool bp_released =
        brakepipe->getPressure() > 0.28;

    const bool epk_interlock = rt_permission;

    const bool oil_ok =
        oil_pump_command ||
        low_oil_temp_bypass;

    const bool common_brake_lk =
        rheostatic_brake_available &&
        pair_excitation_contactors &&
        main_switch->getState() &&
        bp_released &&
        epk_interlock &&
        oil_ok &&
        !rt_protection_trip;

    const bool group_vu61 =
        fan_command[FAN3_IDX];

    const bool group_vu62 =
        fan_command[FAN4_IDX];

    lk_permission[TED1] =
        common_brake_lk &&
        group_vu61;

    lk_permission[TED2] =
        common_brake_lk &&
        group_vu61;

    lk_permission[TED3] =
        common_brake_lk &&
        group_vu62;

    lk_permission[TED4] =
        common_brake_lk &&
        group_vu62;

    for (size_t i = 0;
         i < line_contactor.size();
         ++i)
    {
        line_contactor[i]->setCommand(
            lk_permission[i],
            true);

        line_contactor[i]->step(t, dt);
    }

    // ----------------------------------------------------------
    // ТЭД как генераторы независимого возбуждения.
    // Каждый якорь работает на собственный R11..R14.
    // ----------------------------------------------------------
    for (size_t i = 0;
         i < traction_motor.size();
         ++i)
    {
        brake_resistor[i]->setLowSpeedShunt(
            low_speed_contactor[i]);

        const bool lk_closed =
            line_contactor[i]->getState();

        const double R_external =
            lk_closed
            ? brake_resistor[i]
                  ->getResistance()
            : 1.0e6;

        traction_motor[i]->setDirection(1);

        traction_motor[i]->setExternalFieldCurrent(
            pair_excitation_contactors
            ? brake_field_current
            : 0.0,
            true);

        traction_motor[i]->setExternalAncorResistance(
            R_external);

        traction_motor[i]->setAncorVoltage(0.0);

        traction_motor[i]->setAncorOmega(
            VL80S_GEAR_RATIO *
            wheel_omega[i]);

        traction_motor[i]->step(t, dt);

        Q_a[i + 1] =
            lk_closed
            ? traction_motor[i]
                  ->getTorque() *
              VL80S_GEAR_RATIO
            : 0.0;

        brake_resistor[i]->setCurrent(
            std::abs(
                traction_motor[i]
                    ->getAncorCurrent()));

        brake_resistor[i]->step(t, dt);
    }

    brake_force_section_n =
        calculateSectionRheostaticBrakeForceN();

    brake_force_est_total_n =
        brake_force_section_n +
        brake_remote_force_n;

    // Защиты после нового интеграционного шага.
    for (size_t i = 0;
         i < traction_motor.size();
         ++i)
    {
        if (std::abs(
                traction_motor[i]
                    ->getAncorCurrent()) >=
            RPT_TRIP_CURRENT)
        {
            rpt_trip[i] = true;
        }
    }

    if (brake_field_current >= RTV2_TRIP_CURRENT)
        rtv2_trip = true;

    if (brake_field_current >= RTV1_TRIP_CURRENT)
        rtv1_trip = true;

    rt_protection_trip =
        rtv2_trip ||
        rtv1_trip ||
        rpt_trip[0] ||
        rpt_trip[1] ||
        rpt_trip[2] ||
        rpt_trip[3];

    bool all_brake_lk_closed = true;

    for (auto *lk : line_contactor)
    {
        all_brake_lk_closed =
            all_brake_lk_closed &&
            lk->getState();
    }

    pneumatic_substitution_request = vl80_brake::substitutionAfterPowerStep(
        brake_rt_lost_demand, brake_cmd_position >= BRAKE_POS_PT,
        rt_permission, pair_excitation_contactors, all_brake_lk_closed,
        rt_protection_trip, brake_remote_protection_trip);

    // Повторная оценка с результатом текущего силового шага.
    brake_interaction->setRheostaticActive(rheostatic_mode_active);
    brake_interaction->setElectricalSubstitutionRequest(pneumatic_substitution_request);
    brake_interaction->setEmergencyRequest(emergency_brake_request);
    brake_interaction->evaluate();

    brake_rt_shadow.endStep(shadow_snapshot());
    return true;
}
