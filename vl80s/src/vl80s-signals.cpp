#include    "vl80s.h"
#include    "dc-motor.h"
#include    "vl80-ekg-8zh.h"
#include    "vl80-line-contactor.h"
#include    "vl80-oil-pump.h"
#include    "vl80-phase-splitter.h"
#include    "vl80-protection-unit.h"
#include    <motor-fan-ac.h>
#include    "vl80-rectifier.h"
#include    "vl80-trac-transformer.h"
#include    <protective-device.h>
#include    "vl80-safety-device.h"
#include    "vl80-sl2m.h"

// Сигналы для модели вл60к
#include    <vl80s-signals.h>

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void VL80s::stepSignalsOutput(double t, double dt)
{
    analogSignal[WHEEL_1] = static_cast<float>(wheel_rotation_angle[0] / 2.0 / Physics::PI);
    analogSignal[WHEEL_2] = static_cast<float>(wheel_rotation_angle[1] / 2.0 / Physics::PI);
    analogSignal[WHEEL_3] = static_cast<float>(wheel_rotation_angle[2] / 2.0 / Physics::PI);
    analogSignal[WHEEL_4] = static_cast<float>(wheel_rotation_angle[3] / 2.0 / Physics::PI);

    // Состояние токоприемников
    analogSignal[PANT1_POS] = pantograph->getRelativeHeight();
    analogSignal[PANT2_POS] = 0.0f;

    /*
    // Вольтметр КС
    analogSignal[STRELKA_KV2] = static_cast<float>(main_switch->getU_out() / 30000.0);

    // Вольтметр ТЭД
    analogSignal[STRELKA_KV1] = static_cast<float>(gauge_KV_motors->getOutput() / 3000.0);

    // Состояние главного выключателя
    analogSignal[GV_POS] = static_cast<float>(main_switch->getKnifePos());

    // Состояние локомотивного светофора
    stepSafetyDevices(t, dt);

    // Состояние контрольных ламп
    analogSignal[SIG_LIGHT_GV] = main_switch->getLampState();
    analogSignal[SIG_LIGHT_GU] = phase_spliter->isNotReady();
    analogSignal[SIG_LIGHT_FR] = phase_spliter->isNotReady();
    analogSignal[SIG_LIGHT_0HP] = static_cast<float>(main_controller->isLongMotionPos());
    analogSignal[SIG_LIGHT_TR] = static_cast<float>(!motor_fans[MV3]->isReady() || !motor_fans[MV4]->isReady());
    analogSignal[SIG_LIGHT_VU1] = static_cast<float>(!motor_fans[MV1]->isReady() || !motor_fans[MV2]->isReady());
    analogSignal[SIG_LIGHT_VU2] = static_cast<float>(!motor_fans[MV5]->isReady() || !motor_fans[MV6]->isReady());
*/
    analogSignal[KONTROLLER] = km->getMainHandlePos();
    analogSignal[REVERS] = km->getReversHandlePos();
    //analogSignal[STRELKA_SELSIN] = main_controller->getSelsinPosition();

    // Положение рукоятки комбинированного крана
    analogSignal[KRAN_KOMBIN] = brake_lock->getCombineCraneHandlePosition();
    // Положение рукоятки УБТ
    analogSignal[KLUCH_367] = brake_lock->getLockHandlePosition();

    // Манометр питательной магистрали
    analogSignal[STRELKA_M_HM] = static_cast<float>(main_reservoir->getPressure() / 1.6);
    // Манометр тормозной магистрали
    analogSignal[STRELKA_M_TM] = static_cast<float>(brakepipe->getPressure() / 1.0);
    // Манометр уравнительного резервуара
    analogSignal[STRELKA_M_UR] = static_cast<float>(brake_crane->getERpressure() / 1.0);
    // Манометр давления в ТЦ
    analogSignal[STRELKA_M_TC] = static_cast<float>(brake_mech[TROLLEY_FWD]->getBCpressure() / 1.0);

    // Положение рукоятки КрМ
    analogSignal[KRAN395_RUK] = static_cast<float>(brake_crane->getHandlePosition());
    // Положение рукоятки КВТ
    analogSignal[KRAN254_RUK] = static_cast<float>(loco_crane->getHandlePosition());
    // Сверхотпуск крана 254 уже опубликован в stepNormalizedOutput()
    // по OUT_VL80_KVT254_HANDLE_SHIFT (431); legacy 193 больше не пишем.
/*
    analogSignal[STRELKA_AMP1] = static_cast<float>(motor[TED1]->getIa() / 1500.0);
    analogSignal[STRELKA_AMP2] = static_cast<float>(motor[TED6]->getIa() / 1500.0);

    analogSignal[STRELKA_SPEED] = speed_meter->getArrowPos();
    analogSignal[VAL_PR_SKOR1] = speed_meter->getShaftPos();
    analogSignal[VAL_PR_SKOR2] = speed_meter->getShaftPos();

    analogSignal[KNOPKA_RB_1] = static_cast<float>(rb[RB_1].getState());
    analogSignal[KNOPKA_RBS] = static_cast<float>(rb[RBS].getState());
    analogSignal[KNOPKA_RBP] = static_cast<float>(rb[RBP].getState());

    // Лампы предварительной световой сигнализации УКБМ
    analogSignal[SIG_LIGHT_PSS_L] = safety_device->getStatePSS();
    analogSignal[SIG_LIGHT_PSS_R] = safety_device->getStatePSS();

    // Лампы локомотивного светофора
    analogSignal[LS_W] = safety_device->getWhiteLamp();
    analogSignal[LS_YK] = safety_device->getRedYellowLamp();
    analogSignal[LS_R] = safety_device->getRedLamp();
    analogSignal[LS_Y] = safety_device->getYellowLamp();
    analogSignal[LS_G] = safety_device->getGreenLamp();
*/

    // Параллельный нормализованный OUT-слой.

    // Этап 5: восстановленные 3СЛ-2М и приборы безопасности
    analogSignal[STRELKA_SPEED] = speed_meter->getArrowPos();
    analogSignal[VAL_PR_SKOR1] = speed_meter->getShaftPos();
    analogSignal[VAL_PR_SKOR2] = speed_meter->getShaftPos();

    analogSignal[KNOPKA_RB_1] = rb_state ? 1.0f : 0.0f;
    analogSignal[KNOPKA_RBP] = rbp_state ? 1.0f : 0.0f;
    analogSignal[KNOPKA_RBS] = rbs_state ? 1.0f : 0.0f;

    analogSignal[SIG_LIGHT_PSS_L] = safety_device->getStatePSS();
    analogSignal[SIG_LIGHT_PSS_R] = safety_device->getStatePSS();
    analogSignal[SIG_LIGHT_PSS_PROPUSK] = 0.0f;

    analogSignal[LS_W] = safety_device->getWhiteLamp();
    analogSignal[LS_YK] = safety_device->getRedYellowLamp();
    analogSignal[LS_R] = safety_device->getRedLamp();
    analogSignal[LS_Y] = safety_device->getYellowLamp();
    analogSignal[LS_G] = safety_device->getGreenLamp();


    // Этап 6: силовая цепь ВЛ80С
    analogSignal[STRELKA_KV2] =
        static_cast<float>(main_switch->getU_out() / 30000.0);

    analogSignal[STRELKA_KV1] =
        static_cast<float>(
            (traction_rectifier[VU1]->getOutputVoltage() +
             traction_rectifier[VU2]->getOutputVoltage()) /
            2.0 / 3000.0);

    analogSignal[GV_POS] =
        static_cast<float>(main_switch->getKnifePos());

    analogSignal[SIG_LIGHT_GV] =
        main_switch->getLampState();

    analogSignal[STRELKA_SELSIN] =
        main_controller->getSelsynPosition();

    analogSignal[SIG_LIGHT_0HP] =
        main_controller->isRunningPosition() ? 1.0f : 0.0f;

    analogSignal[STRELKA_AMP1] =
        static_cast<float>(
            traction_motor[TED1]->getAncorCurrent() / 1500.0);

    analogSignal[STRELKA_AMP2] =
        static_cast<float>(
            traction_motor[TED4]->getAncorCurrent() / 1500.0);


    // Этап 6.2: вспомогательные машины.
    analogSignal[SIG_LIGHT_FR] =
        phase_splitter->isReady() ? 1.0f : 0.0f;

    analogSignal[SIG_LIGHT_TR] =
        transformer_cooling_interlock_ok ? 0.0f : 1.0f;


    // Этап 6.3: защиты силовой цепи.
    analogSignal[SIG_LIGHT_RP] =
        (traction_protection->isRPTrip(0) ||
         traction_protection->isRPTrip(1) ||
         traction_protection->isRPTrip(2) ||
         traction_protection->isRPTrip(3))
        ? 1.0f : 0.0f;

    analogSignal[SIG_LIGHT_RZ_RKZ] =
        traction_protection->isGroundTrip() ? 1.0f : 0.0f;

    analogSignal[SIG_LIGHT_VU1] =
        traction_protection->isBRDTrip(VU1) ? 1.0f : 0.0f;

    analogSignal[SIG_LIGHT_VU2] =
        traction_protection->isBRDTrip(VU2) ? 1.0f : 0.0f;

    // Лампа ТД формируется только здесь. Проверяем фактическое состояние
    // всех четырёх ЛК51..54: достаточно одного разомкнутого контактора.
    bool any_lk_off = false;
    for (auto *lk : line_contactor)
        any_lk_off = any_lk_off || !lk->getState();

    // Лампа включена (1.0f), если разомкнут хотя бы один ЛК ИЛИ сохранён
    // флаг срабатывания любого РП1..РП4. РП учитываются независимо от ЛК.
    // Лампа погашена (0.0f) только при всех замкнутых ЛК и отсутствии РП.
    analogSignal[SIG_LIGHT_TD] =
        (any_lk_off ||
         traction_protection->isRPTrip(0) ||
         traction_protection->isRPTrip(1) ||
         traction_protection->isRPTrip(2) ||
         traction_protection->isRPTrip(3))
        ? 1.0f : 0.0f;

    stepNormalizedOutput();
}
