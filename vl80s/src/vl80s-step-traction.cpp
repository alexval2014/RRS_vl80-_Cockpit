#include "vl80s.h"

#include "dc-motor.h"
#include "vl80-ekg-8zh.h"
#include "vl80-fault-model.h"
#include "vl80-line-contactor.h"
#include "vl80-protection-unit.h"
#include "vl80-rectifier.h"
#include "vl80-smoothing-reactor.h"
#include "vl80-trac-transformer.h"
#include "vl80-transformer-cooling-control.h"
#include "vl80-transition-reactor.h"

#include <automatic-train-stop.h>
#include <protective-device.h>

#include <algorithm>
#include <cmath>

namespace
{
constexpr double VL80S_GEAR_RATIO = 88.0 / 21.0;
constexpr double VL80S_NORMAL_FIELD = 0.96;
constexpr double VL80S_OP1 = 0.70;
constexpr double VL80S_OP2 = 0.52;
constexpr double VL80S_OP3 = 0.43;
constexpr double VL80S_TRACTION_EFFICIENCY_EST = 0.90;
}

int VL80s::tractionDirection() const
{
    switch (traction_cmd_revers_pos)
    {
    case REVERS_POS_BACKWARD:
        return -1;

    case REVERS_POS_FORWARD:
    case REVERS_POS_OP1:
    case REVERS_POS_OP2:
    case REVERS_POS_OP3:
        return 1;

    default:
        return 0;
    }
}

double VL80s::tractionFieldBeta() const
{
    switch (traction_cmd_revers_pos)
    {
    case REVERS_POS_OP1:
        return VL80S_OP1;
    case REVERS_POS_OP2:
        return VL80S_OP2;
    case REVERS_POS_OP3:
        return VL80S_OP3;
    default:
        return VL80S_NORMAL_FIELD;
    }
}

double VL80s::estimatePrimaryTractionCurrent() const
{
    const double U_primary =
        std::abs(main_switch->getU_out());

    if (U_primary < 1000.0)
        return 0.0;

    const double I_vu61 =
        std::max(
            0.0,
            traction_motor[TED1]->getAncorCurrent() +
            traction_motor[TED2]->getAncorCurrent());

    const double I_vu62 =
        std::max(
            0.0,
            traction_motor[TED3]->getAncorCurrent() +
            traction_motor[TED4]->getAncorCurrent());

    const double P_dc =
        traction_bus_voltage[VU1] * I_vu61 +
        traction_bus_voltage[VU2] * I_vu62;

    if (P_dc <= 0.0)
        return 0.0;

    return P_dc /
           (U_primary *
            VL80S_TRACTION_EFFICIENCY_EST);
}

void VL80s::updateTractionProtectionInputs(
    bool reset_command)
{
    for (size_t i = 0;
         i < traction_motor.size();
         ++i)
    {
        traction_protection->setMotorCurrent(
            i,
            traction_motor[i]->getAncorCurrent());
    }

    primary_current_estimate =
        std::max(
            traction_transformer->getPrimaryCurrent(),
            fault_model->getPrimaryCurrentFloorA());

    traction_protection->setPrimaryCurrent(
        primary_current_estimate);

    traction_protection->setBRDDifferentialCurrent(
        VU1,
        fault_model->getBRDDifferentialCurrent(VU1));

    traction_protection->setBRDDifferentialCurrent(
        VU2,
        fault_model->getBRDDifferentialCurrent(VU2));

    traction_protection->setGroundFaultDetected(
        fault_model->isGroundFaultDetected());

    traction_protection->setEKG204TripDetected(
        fault_model->isEKG204Trip());

    traction_protection->setAuxCurrent(
        std::max(
            traction_transformer->getOwnNeedsCurrent(),
            fault_model->getAuxWindingFaultCurrentA()));

    traction_protection->evaluate(
        reset_command);
}

void VL80s::stepTractionPower(const double &t,
                              const double &dt)
{
    // Этап 6.5: при РТ или переключении 49/50 тяговая ветвь
    // в этом кадре не рассчитывается.
    if (stepRheostaticBrake(t, dt))
        return;

    if (!traction_cmd_valid)
    {
        traction_cmd_main_pos = POS_0;
        traction_cmd_revers_pos = REVERS_POS_0;
        traction_cmd_enable = false;
        traction_cmd_gv_state = false;
        traction_cmd_gv_return = false;
    }

    const int dir_state =
        tractionDirection();

    const double beta =
        tractionFieldBeta();

    // ----------------------------------------------------------
    // 0. Защиты по предыдущему состоянию.
    // ----------------------------------------------------------
    updateTractionProtectionInputs(
        traction_cmd_gv_return);

    gv_protection_chain_ok =
        traction_protection
            ->isProtectionChainOk();

    // ----------------------------------------------------------
    // 1. ГВ.
    // ----------------------------------------------------------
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
    // 2. ЛК51..54.
    // ----------------------------------------------------------
    const bool bp_released =
        brakepipe->getPressure() > 0.30;

    const bool epk_interlock =
        safetyTractionAllowed();

    const bool revers_interlock =
        (dir_state != 0);

    const bool km_not_zero =
        traction_cmd_main_pos != POS_0;

    const bool oil_contactor_133 =
        transformer_cooling_control
            ->isContactor133Closed();

    const bool relay_247_bypass =
        transformer_cooling_control
            ->isRelay247Energized();

    // SOURCE: 3K133 and ZK247 are parallel in the LK51-54 coil circuit.
    lk_oil_interlock_ok =
        transformer_cooling_control
            ->isLKOilInterlockClosed();

    const bool contactor_129_mv3 =
        fan_command[FAN3_IDX];

    const bool contactor_130_mv4 =
        fan_command[FAN4_IDX];

    lk_vu61_interlock_ok =
        contactor_129_mv3;

    lk_vu62_interlock_ok =
        contactor_130_mv4;

    const bool common_lk_chain =
        traction_cmd_enable &&
        main_switch->getState() &&
        bp_released &&
        epk_interlock &&
        revers_interlock &&
        km_not_zero &&
        lk_oil_interlock_ok &&
        gv_protection_chain_ok;

    lk_permission[TED1] =
        common_lk_chain &&
        lk_vu61_interlock_ok;

    lk_permission[TED2] =
        common_lk_chain &&
        lk_vu61_interlock_ok;

    lk_permission[TED3] =
        common_lk_chain &&
        lk_vu62_interlock_ok;

    lk_permission[TED4] =
        common_lk_chain &&
        lk_vu62_interlock_ok;

    const bool lk_reclose_allowed =
        main_controller->isLKAllowed();

    for (size_t i = 0;
         i < line_contactor.size();
         ++i)
    {
        line_contactor[i]->setCommand(
            lk_permission[i],
            lk_reclose_allowed);

        line_contactor[i]->step(t, dt);
    }

    // ----------------------------------------------------------
    // 3. ЭКГ-8Ж.
    //
    // В 6.4 ЭКГ самостоятельно ведёт 34 силовых контактора
    // и трёхфазную последовательность каждой коммутации:
    // А/Б/В/Г OPEN -> ПС/ПО -> А/Б/В/Г CLOSE.
    // ----------------------------------------------------------
    main_controller->enable(
        traction_cmd_enable &&
        main_switch->getState() &&
        gv_protection_chain_ok);

    main_controller->setKMMainPosition(
        traction_cmd_main_pos);

    main_controller->step(t, dt);

    // ----------------------------------------------------------
    // 4. Тяговый трансформатор.
    //
    // Старой формулы position -> voltage больше нет.
    // Номинальные напряжения двух полуобмоток задаёт
    // контактное состояние ЭКГ.
    // ----------------------------------------------------------
    // Токи групп ТЭД из предыдущего интеграционного шага.
    // В 6.9A они становятся реальной электрической нагрузкой вторичных
    // обмоток, поэтому должны быть известны до расчёта трансформатора.
    const double I_group1 =
        std::max(
            0.0,
            traction_motor[TED1]->getAncorCurrent() +
            traction_motor[TED2]->getAncorCurrent());

    const double I_group2 =
        std::max(
            0.0,
            traction_motor[TED3]->getAncorCurrent() +
            traction_motor[TED4]->getAncorCurrent());

    traction_transformer->setPrimaryVoltage(
        main_switch->getU_out());

    traction_transformer
        ->setEKGNominalBranchVoltages(
            main_controller
                ->getNominalBranchVoltageLeft(),
            main_controller
                ->getNominalBranchVoltageRight());

    traction_transformer->setTractionLoadCurrents(
        I_group1,
        I_group2);

    // Fault 6855: primary short is deliberately kept as the functional
    // current floor introduced in 6.8; RMT then trips through the normal
    // protection chain. No invented short-circuit impedance is added here.
    traction_transformer->setPrimaryFaultCurrentFloor(
        fault_model->getPrimaryCurrentFloorA());

    // Fault 6853: short of the own-needs winding collapses the 406-V
    // terminal and feeds its functional short current into relay 113.
    traction_transformer->setOwnNeedsShortFault(
        fault_model->isFault(
            VL80FaultModel::FAULT_AUX_WINDING_SHORT),
        fault_model->getAuxWindingFaultCurrentA());

    traction_transformer->step(t, dt);

    // ----------------------------------------------------------
    // 5. ПРА-48.
    // ----------------------------------------------------------
    const double U_section =
        traction_transformer
            ->getSectionVoltage();

    transition_reactor[VU1]->setMode(
        static_cast<int>(
            main_controller->getPRAModeLeft()));

    transition_reactor[VU1]->setLoadCurrent(
        I_group1);

    transition_reactor[VU1]->setSectionVoltage(
        U_section);

    transition_reactor[VU1]->step(t, dt);

    transition_reactor[VU2]->setMode(
        static_cast<int>(
            main_controller->getPRAModeRight()));

    transition_reactor[VU2]->setLoadCurrent(
        I_group2);

    transition_reactor[VU2]->setSectionVoltage(
        U_section);

    transition_reactor[VU2]->step(t, dt);

    const double U_to_vu61 =
        std::max(
            0.0,
            traction_transformer
                ->getTractionVoltage1() -
            transition_reactor[VU1]
                ->getVoltageDrop());

    const double U_to_vu62 =
        std::max(
            0.0,
            traction_transformer
                ->getTractionVoltage2() -
            transition_reactor[VU2]
                ->getVoltageDrop());

    // ----------------------------------------------------------
    // 6. ВУ61 / ВУ62.
    // ----------------------------------------------------------
    traction_rectifier[VU1]->setInputVoltage(
        U_to_vu61);

    traction_rectifier[VU1]->setOutputCurrent(
        I_group1);

    traction_rectifier[VU1]->step(t, dt);

    traction_rectifier[VU2]->setInputVoltage(
        U_to_vu62);

    traction_rectifier[VU2]->setOutputCurrent(
        I_group2);

    traction_rectifier[VU2]->step(t, dt);

    // ----------------------------------------------------------
    // 7. Сглаживающие реакторы РС55 / РС56.
    // ----------------------------------------------------------
    smoothing_reactor[VU1]->setCurrent(
        I_group1);

    smoothing_reactor[VU1]->step(t, dt);

    smoothing_reactor[VU2]->setCurrent(
        I_group2);

    smoothing_reactor[VU2]->step(t, dt);

    traction_bus_voltage[VU1] =
        std::max(
            0.0,
            traction_rectifier[VU1]
                ->getOutputVoltage() -
            smoothing_reactor[VU1]
                ->getVoltageDrop());

    traction_bus_voltage[VU2] =
        std::max(
            0.0,
            traction_rectifier[VU2]
                ->getOutputVoltage() -
            smoothing_reactor[VU2]
                ->getVoltageDrop());

    // ----------------------------------------------------------
    // 8. НБ-418К6.
    // ----------------------------------------------------------
    for (size_t i = 0;
         i < traction_motor.size();
         ++i)
    {
        const size_t vu_idx =
            (i < 2) ? VU1 : VU2;

        const double U_motor =
            traction_bus_voltage[vu_idx] *
            static_cast<double>(
                line_contactor[i]->getState());

        traction_motor[i]->setDirection(
            dir_state);

        traction_motor[i]->setFieldWeak(
            beta);

        traction_motor[i]->setAncorVoltage(
            U_motor);

        traction_motor[i]->setAncorOmega(
            VL80S_GEAR_RATIO *
            wheel_omega[i]);

        traction_motor[i]->step(t, dt);

        Q_a[i + 1] =
            traction_motor[i]->getTorque() *
            VL80S_GEAR_RATIO;
    }

    updateTractionProtectionInputs(false);
}
