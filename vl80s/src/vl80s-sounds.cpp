#include    "vl80s.h"
#include    <vl80-line-contactor.h>
#include    <relay.h>
#include    "vl80-phase-splitter.h"
#include    <motor-compressor-ac.h>
#include    <motor-fan-ac.h>
#include    "vl80-ekg-8zh.h"
#include    "vl80-trac-transformer.h"
#include    <protective-device.h>
#include    "vl80-sl2m.h"
#include    <automatic-train-stop.h>

// Сигналы для модели вл60к
#include    <vl80s-signals.h>

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void VL80s::stepSoundSignalsOutput(double t, double dt)
{
    (void) t;
    (void) dt;
    // Свисток и тифон
    analogSignal[SOUND_SVISTOK] = horn->getSoundSignal(TrainHorn::SVISTOK_SOUND);
    analogSignal[SOUND_TIFON] = horn->getSoundSignal(TrainHorn::TIFON_SOUND);
    analogSignal[SOUND_SAND_DELIVERY] = sand_system->getSoundSignal();
    // Реверсор и контроллер
    analogSignal[SOUND_REVERSOR] = km->getSoundSignal(ControllerKM84::REVERS_CHANGE_POS_SOUND);
    analogSignal[SOUND_CONTROLLER] = km->getSoundSignal(ControllerKM84::MAIN_CHANGE_POS_SOUND);
/*
    // Серводвигатель ЭКГ, ручное и автоматическое движение
    analogSignal[SOUND_EKG_ONE] = main_controller->getSoundSignal(EKG_8G::CHANGE_POS_ONE_SOUND);
    analogSignal[SOUND_EKG_AUTO] = main_controller->getSoundSignal(EKG_8G::CHANGE_POS_AUTO_SOUND);

    // Скоростемер
    analogSignal[SOUND_SPEED_METER_SL2M] = speed_meter->getSoundSignal();
*/
    analogSignal[SOUND_REVERS_HANDLE_INSERTED] = km->getSoundSignal(ControllerKM84::HANDLE_INSERTED_SOUND);
    analogSignal[SOUND_REVERS_HANDLE_REMOVED] = km->getSoundSignal(ControllerKM84::HANDLE_REMOVED_SOUND);
    // Native handle/key events, following EP1M.
    analogSignal[SOUND_BRAKE_LOCK_HANDLE_INSERTED] = brake_lock->getSoundSignal(PneumoBrakeLock::LOCK_HANDLE_INSERTED);
    analogSignal[SOUND_BRAKE_LOCK_HANDLE_REMOVED] = brake_lock->getSoundSignal(PneumoBrakeLock::LOCK_HANDLE_REMOVED);
    analogSignal[SOUND_EPK_KEY_INSERTED] = epk->getSoundSignal(AutoTrainStop::KEY_INSERTED);
    analogSignal[SOUND_EPK_KEY_REMOVED] = epk->getSoundSignal(AutoTrainStop::KEY_REMOVED);

    // Actual apparatus state changes, not command signals.
    analogSignal[SOUND_LK51] = line_contactor[0] ? line_contactor[0]->getSoundSignal(Trigger::CHANGE_SOUND) : 0.0f;
    analogSignal[SOUND_LK52] = line_contactor[1] ? line_contactor[1]->getSoundSignal(Trigger::CHANGE_SOUND) : 0.0f;
    analogSignal[SOUND_LK53] = line_contactor[2] ? line_contactor[2]->getSoundSignal(Trigger::CHANGE_SOUND) : 0.0f;
    analogSignal[SOUND_LK54] = line_contactor[3] ? line_contactor[3]->getSoundSignal(Trigger::CHANGE_SOUND) : 0.0f;
    analogSignal[SOUND_CONTACTOR46] = excitation_contactor[0] ? excitation_contactor[0]->getSoundSignal(Trigger::CHANGE_SOUND) : 0.0f;
    analogSignal[SOUND_CONTACTOR47] = excitation_contactor[1] ? excitation_contactor[1]->getSoundSignal(Trigger::CHANGE_SOUND) : 0.0f;
    analogSignal[SOUND_RELAY_K135] = K135 ? K135->getSoundSignal(Relay::CHANGE_SOUND) : 0.0f;

    // Устройство блокировки тормозов
    analogSignal[SOUND_BRAKE_LOCK_CHANGE_LOCK_POS] = brake_lock->getSoundSignal(PneumoBrakeLock::LOCK_STATE_CHANGED);
    analogSignal[SOUND_BRAKE_LOCK_CHANGE_COMB_POS] = brake_lock->getSoundSignal(PneumoBrakeLock::CHANGE_COMB_POS_SOUND);
    analogSignal[SOUND_BRAKE_LOCK_BP_DRAIN_FLOW] = brake_lock->getSoundSignal(PneumoBrakeLock::BP_DRAIN_FLOW_SOUND);
    // Кран поездного тормоза
    analogSignal[SOUND_BRAKE_CRANE_CHANGE_POS] = brake_crane->getSoundSignal(BrakeCrane::CHANGE_POS_SOUND);
    analogSignal[SOUND_BRAKE_CRANE_ER_STAB_FLOW] = brake_crane->getSoundSignal(BrakeCrane::ER_STAB_SOUND);
    analogSignal[SOUND_BRAKE_CRANE_ER_FILL_FLOW] = brake_crane->getSoundSignal(BrakeCrane::ER_FILL_FLOW_SOUND);
    analogSignal[SOUND_BRAKE_CRANE_ER_DRAIN_FLOW] = brake_crane->getSoundSignal(BrakeCrane::ER_DRAIN_FLOW_SOUND);
    analogSignal[SOUND_BRAKE_CRANE_BP_FILL_FLOW] = brake_crane->getSoundSignal(BrakeCrane::BP_FILL_FLOW_SOUND);
    analogSignal[SOUND_BRAKE_CRANE_BP_DRAIN_FLOW] = brake_crane->getSoundSignal(BrakeCrane::BP_DRAIN_FLOW_SOUND);
    // Кран локомотивного тормоза
    analogSignal[SOUND_LOCO_CRANE_CHANGE_POS] = loco_crane->getSoundSignal(LocoCrane::CHANGE_POS_SOUND);
    analogSignal[SOUND_LOCO_CRANE_BC_FILL_FLOW] = loco_crane->getSoundSignal(LocoCrane::BC_FILL_FLOW_SOUND);
    analogSignal[SOUND_LOCO_CRANE_BC_DRAIN_FLOW] = loco_crane->getSoundSignal(LocoCrane::BC_DRAIN_FLOW_SOUND);

    // Звуки в движении
    double Vkmh = abs(velocity) * Physics::kmh;
    analogSignal[SOUND_5_10] = sound_state_t::createSoundSignal((Vkmh > 1.0) && (Vkmh <= 10.0), Vkmh / 5.0);
    analogSignal[SOUND_10_20] = sound_state_t::createSoundSignal((Vkmh > 10.0) && (Vkmh <= 20.0));
    analogSignal[SOUND_20_30] = sound_state_t::createSoundSignal((Vkmh > 20.0) && (Vkmh <= 30.0));
    analogSignal[SOUND_30_40] = sound_state_t::createSoundSignal((Vkmh > 30.0) && (Vkmh <= 40.0));
    analogSignal[SOUND_40_50] = sound_state_t::createSoundSignal((Vkmh > 40.0) && (Vkmh <= 50.0));
    analogSignal[SOUND_50_60] = sound_state_t::createSoundSignal((Vkmh > 50.0) && (Vkmh <= 60.0));
    analogSignal[SOUND_60_70] = sound_state_t::createSoundSignal((Vkmh > 60.0) && (Vkmh <= 70.0));
    analogSignal[SOUND_70_80] = sound_state_t::createSoundSignal((Vkmh > 70.0) && (Vkmh <= 80.0));
    analogSignal[SOUND_80_90] = sound_state_t::createSoundSignal((Vkmh > 80.0) && (Vkmh <= 90.0));
    analogSignal[SOUND_90_100] = sound_state_t::createSoundSignal((Vkmh > 90.0) && (Vkmh <= 100.0));
    analogSignal[SOUND_100_110] = sound_state_t::createSoundSignal((Vkmh > 100.0) && (Vkmh <= 110.0));
    analogSignal[SOUND_110_X] = sound_state_t::createSoundSignal(Vkmh > 110.0);

    // Токоприёмники
    analogSignal[SOUND_PANT_FWD_UP] = pantograph->getSoundSignal(Pantograph::UP_SOUND);
    analogSignal[SOUND_PANT_FWD_DOWN] = pantograph->getSoundSignal(Pantograph::DOWN_SOUND);
    analogSignal[SOUND_PANT_BWD_UP] = 0.0f;
    analogSignal[SOUND_PANT_BWD_DOWN] = 0.0f;
    /*
    // Главный выключатель
    analogSignal[SOUND_GV_ON] = main_switch->getSoundSignal(ProtectiveDevice::ON_SOUND);
    analogSignal[SOUND_GV_OFF] = main_switch->getSoundSignal(ProtectiveDevice::OFF_SOUND);
    // Трансформатор
    analogSignal[SOUND_TRANSFORMER] = trac_trans->getSoundSignal();

    // Песочница публикуется вне блока отключённых старых звуков.
    // Мотор-вентиляторы
    analogSignal[SOUND_FAN6] = motor_fans[MV6]->getSoundSignal();
    analogSignal[SOUND_FAN5] = motor_fans[MV5]->getSoundSignal();
    analogSignal[SOUND_FAN4] = motor_fans[MV4]->getSoundSignal();
    analogSignal[SOUND_FAN3] = motor_fans[MV3]->getSoundSignal();
    analogSignal[SOUND_FAN2] = motor_fans[MV2]->getSoundSignal();
    analogSignal[SOUND_FAN1] = motor_fans[MV1]->getSoundSignal();
    // Мотор-компрессор
    analogSignal[SOUND_COMPR] = motor_compressor->getSoundSignal();
    // Фазорасщепитель
    analogSignal[SOUND_PHASESPLITTER] = phase_spliter->getSoundSignal();

    // Тяговые электродвигатели
    analogSignal[SOUND_TRACTION_ELETROENGINE_1] = motor[TED1]->getSoundSignal();
    analogSignal[SOUND_TRACTION_ELETROENGINE_2] = motor[TED2]->getSoundSignal();
    analogSignal[SOUND_TRACTION_ELETROENGINE_3] = motor[TED3]->getSoundSignal();
    analogSignal[SOUND_TRACTION_ELETROENGINE_4] = motor[TED4]->getSoundSignal();
    analogSignal[SOUND_TRACTION_ELETROENGINE_5] = motor[TED5]->getSoundSignal();
    analogSignal[SOUND_TRACTION_ELETROENGINE_6] = motor[TED6]->getSoundSignal();

    // ЭПК
    analogSignal[SOUND_EPK_ON] = key_epk.getSoundSignal(Trigger::ON_SOUND);
    analogSignal[SOUND_EPK_OFF] = key_epk.getSoundSignal(Trigger::OFF_SOUND);
    analogSignal[SOUND_EPK] = epk->getSoundSignal();
*/

    // Этап 5: скоростемер и ЭПК-150
    analogSignal[SOUND_SPEED_METER_SL2M] =
        speed_meter->getSoundSignal();

    analogSignal[SOUND_EPK_ON] =
        epk->getSoundSignal(AutoTrainStop::KEY_STATE_ON);

    analogSignal[SOUND_EPK_OFF] =
        epk->getSoundSignal(AutoTrainStop::KEY_STATE_OFF);

    analogSignal[SOUND_EPK] =
        epk->getSoundSignal(AutoTrainStop::AUTOSTOP_WHISTLE);


    // Этап 6: ГВ, трансформатор, ЭКГ-8Ж
    analogSignal[SOUND_GV_ON] =
        main_switch->getSoundSignal(ProtectiveDevice::ON_SOUND);

    analogSignal[SOUND_GV_OFF] =
        main_switch->getSoundSignal(ProtectiveDevice::OFF_SOUND);

    analogSignal[SOUND_TRANSFORMER] =
        traction_transformer->getSoundSignal();

    analogSignal[SOUND_EKG_ONE] =
        main_controller->getSoundSignal(
            VL80EKG8Zh::CHANGE_POS_ONE_SOUND);

    analogSignal[SOUND_EKG_AUTO] =
        main_controller->getSoundSignal(
            VL80EKG8Zh::CHANGE_POS_AUTO_SOUND);


    // Этап 6.2: ФР, МВ1-МВ4 и МК
    analogSignal[SOUND_FAN1] =
        motor_fans[FAN1_IDX]->getSoundSignal();
    analogSignal[SOUND_FAN2] =
        motor_fans[FAN2_IDX]->getSoundSignal();
    analogSignal[SOUND_FAN3] =
        motor_fans[FAN3_IDX]->getSoundSignal();
    analogSignal[SOUND_FAN4] =
        motor_fans[FAN4_IDX]->getSoundSignal();

    analogSignal[SOUND_FAN5] = 0.0f;
    analogSignal[SOUND_FAN6] = 0.0f;

    analogSignal[SOUND_COMPR] =
        motor_compressor->getSoundSignal();

    analogSignal[SOUND_PHASESPLITTER] =
        phase_splitter->getSoundSignal();

}
