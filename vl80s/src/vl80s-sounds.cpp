#include    "vl80s.h"
#include    <pneumo-anglecock.h>
#include    <pneumo-hose.h>
#include    <pneumo-electro-valve.h>
#include    <vl80-line-contactor.h>
#include    <relay.h>
#include    <vl80-brake-switch.h>
#include    <vl80-apparatus-sound.h>
#include    <vl80-thermal-relay-trt.h>
#include    <vl80-protection-unit.h>
#include    <vl80-oil-pump.h>
#include    <vl80-transformer-cooling-control.h>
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
#include    <shield-215.h>
#include    <shield-216.h>
#include    <shield-225.h>
#include    <shield-226.h>
#include    <shield-227.h>
#include    <shield-228.h>
#include    <shield-229.h>

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
#include <pneumo-relay.h>

void VL80s::stepSoundSignalsOutput(double t, double dt)
{
    (void) t;
    (void) dt;
    // Свисток и тифон
    analogSignal[SOUND_SVISTOK] = horn->getSoundSignal(TrainHorn::SVISTOK_SOUND);
    analogSignal[SOUND_TIFON] = horn->getSoundSignal(TrainHorn::TIFON_SOUND);
    // Native horn state and pressure-derived volume; no pneumatic changes.
    auto publishHornEdge = [this](size_t index, size_t native_id,
                                  size_t start_id, size_t stop_id)
    {
        const auto state = horn->getSoundState(native_id);
        auto &edge = horn_sound_edges[index];
        edge.observe(true, state.state != 0 && state.volume > 0.0f,
                     state.volume);
        analogSignal[start_id] = edge.startSignal();
        analogSignal[stop_id] = edge.stopSignal();
    };
    publishHornEdge(0, TrainHorn::SVISTOK_SOUND, SOUND_SVISTOK_START, SOUND_SVISTOK_STOP);
    publishHornEdge(1, TrainHorn::TIFON_SOUND, SOUND_TIFON_START, SOUND_TIFON_STOP);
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

    analogSignal[SOUND_S225_LOCO_SIGNALING_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_LOCO_SIGNALING, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_LOCO_SIGNALING_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_LOCO_SIGNALING, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CHECK_ALSN_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CHECK_ALSN, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CHECK_ALSN_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CHECK_ALSN, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_TAILLIGHT_RIGHT_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_TAILLIGHT_RIGHT, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_TAILLIGHT_RIGHT_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_TAILLIGHT_RIGHT, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_TAILLIGHT_LEFT_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_TAILLIGHT_LEFT, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_TAILLIGHT_LEFT_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_TAILLIGHT_LEFT, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_GAUGES_LIGHT_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_GAUGES_LIGHT, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_GAUGES_LIGHT_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_GAUGES_LIGHT, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_BOGIE_LIGHT_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_BOGIE_LIGHT, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_BOGIE_LIGHT_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_BOGIE_LIGHT, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_LIGHT_HIGH_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_LIGHT_HIGH, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_LIGHT_HIGH_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_LIGHT_HIGH, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_LIGHT_LOW_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_LIGHT_LOW, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_LIGHT_LOW_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_LIGHT_LOW, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_HEAT_2_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_HEAT_2, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_HEAT_2_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_HEAT_2, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_HEAT_3_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_HEAT_3, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_CAB_HEAT_3_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_CAB_HEAT_3, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_SVISTOK_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_SVISTOK, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_SVISTOK_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_SVISTOK, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_TIFON_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_TIFON, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_TIFON_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_TIFON, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_DOCS_LIGHT1_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_DOCS_LIGHT1, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_DOCS_LIGHT1_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_DOCS_LIGHT1, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_DOCS_LIGHT2_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_DOCS_LIGHT2, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_DOCS_LIGHT2_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_DOCS_LIGHT2, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S225_GREEN_LIGHT_ON] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_GREEN_LIGHT, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S225_GREEN_LIGHT_OFF] = shield_225 ? shield_225->getTumblerSoundSignal(Shield_225::TUMBLER_GREEN_LIGHT, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S226_COMPRESSOR_ON] = shield_226 ? shield_226->getTumblerSoundSignal(Shield_226::TUMBLER_COMPRESSOR, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S226_COMPRESSOR_OFF] = shield_226 ? shield_226->getTumblerSoundSignal(Shield_226::TUMBLER_COMPRESSOR, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S226_FAN2_ON] = shield_226 ? shield_226->getTumblerSoundSignal(Shield_226::TUMBLER_FAN2, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S226_FAN2_OFF] = shield_226 ? shield_226->getTumblerSoundSignal(Shield_226::TUMBLER_FAN2, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S226_FAN4_ON] = shield_226 ? shield_226->getTumblerSoundSignal(Shield_226::TUMBLER_FAN4, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S226_FAN4_OFF] = shield_226 ? shield_226->getTumblerSoundSignal(Shield_226::TUMBLER_FAN4, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_WITHOUT_PHASE_SPLITTER_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_WITHOUT_PHASE_SPLITTER_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_PHASE_SPLITTER_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_PHASE_SPLITTER, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_PHASE_SPLITTER_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_PHASE_SPLITTER, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_FAN1_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_FAN1, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_FAN1_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_FAN1, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_FAN3_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_FAN3, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_FAN3_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_FAN3, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_OILPUMP_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_OILPUMP, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_OILPUMP_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_OILPUMP, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_LOW_OIL_TEMPERATURE_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_LOW_OIL_TEMPERATURE, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_LOW_OIL_TEMPERATURE_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_LOW_OIL_TEMPERATURE, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S227_AUX_COMPRESSOR_ON] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_AUX_COMPRESSOR, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S227_AUX_COMPRESSOR_OFF] = shield_227 ? shield_227->getTumblerSoundSignal(Shield_227::TUMBLER_AUX_COMPRESSOR, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S228_SVISTOK_ON] = shield_228 ? shield_228->getTumblerSoundSignal(Shield_228::TUMBLER_SVISTOK, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S228_SVISTOK_OFF] = shield_228 ? shield_228->getTumblerSoundSignal(Shield_228::TUMBLER_SVISTOK, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S228_TIFON_ON] = shield_228 ? shield_228->getTumblerSoundSignal(Shield_228::TUMBLER_TIFON, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S228_TIFON_OFF] = shield_228 ? shield_228->getTumblerSoundSignal(Shield_228::TUMBLER_TIFON, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S228_SAND_ON] = shield_228 ? shield_228->getTumblerSoundSignal(Shield_228::TUMBLER_SAND, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S228_SAND_OFF] = shield_228 ? shield_228->getTumblerSoundSignal(Shield_228::TUMBLER_SAND, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S229_SAND_ON] = shield_229 ? shield_229->getTumblerSoundSignal(Shield_229::TUMBLER_SAND, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S229_SAND_OFF] = shield_229 ? shield_229->getTumblerSoundSignal(Shield_229::TUMBLER_SAND, Trigger::OFF_SOUND) : 0.0f;

    analogSignal[SOUND_S215_VA1_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA1, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA1_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA1, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA2_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA2, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA2_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA2, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA3_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA3, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA3_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA3, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA4_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA4, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA4_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA4, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA5_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA5, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA5_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA5, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA6_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA6, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA6_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA6, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA7_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA7, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA7_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA7, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA8_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA8, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA8_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA8, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA9_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA9, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA9_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA9, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA10_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA10, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA10_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA10, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA11_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA11, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA11_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA11, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA12_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA12, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA12_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA12, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA13_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA13, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA13_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA13, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA14_ON] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA14, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S215_VA14_OFF] = shield_215 ? shield_215->getAZVSoundSignal(Shield_215::VA14, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA32_ON] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA32, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA32_OFF] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA32, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA33_ON] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA33, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA33_OFF] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA33, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA34_ON] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA34, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA34_OFF] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA34, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA35_ON] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA35, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA35_OFF] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA35, Trigger::OFF_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA36_ON] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA36, Trigger::ON_SOUND) : 0.0f;
    analogSignal[SOUND_S216_VA36_OFF] = shield_216 ? shield_216->getAZVSoundSignal(Shield_216::VA36, Trigger::OFF_SOUND) : 0.0f;

    // Observe actual apparatus states; first observation is silent.
    auto apparatusSound = [this](size_t idx, bool available, bool state) -> float
    {
        return vl80_audio::observeApparatus(apparatus_sound_edges[idx],
                                           apparatus_sound_initialized[idx],
                                           available, state);
    };
    analogSignal[SOUND_CONTACTOR31] = apparatusSound(0, true, low_speed_contactor[0]);
    analogSignal[SOUND_CONTACTOR32] = apparatusSound(1, true, low_speed_contactor[1]);
    analogSignal[SOUND_CONTACTOR33] = apparatusSound(2, true, low_speed_contactor[2]);
    analogSignal[SOUND_CONTACTOR34] = apparatusSound(3, true, low_speed_contactor[3]);
    analogSignal[SOUND_BRAKE_SWITCH_BRAKE] = apparatusSound(4, brake_switch != nullptr, brake_switch && brake_switch->isBrakePosition());
    analogSignal[SOUND_BRAKE_SWITCH_TRACTION] = apparatusSound(5, brake_switch != nullptr, brake_switch && brake_switch->isTractionPosition());
    analogSignal[SOUND_TRT153] = apparatusSound(6, trt153 != nullptr, trt153 && trt153->isTripped());
    analogSignal[SOUND_TRT155] = apparatusSound(7, trt155 != nullptr, trt155 && trt155->isTripped());

    analogSignal[SOUND_PROTECTION_RMT] = apparatusSound(8, traction_protection != nullptr, traction_protection && traction_protection->isRMTTrip());
    analogSignal[SOUND_PROTECTION_RP1] = apparatusSound(9, traction_protection != nullptr, traction_protection && traction_protection->isRPTrip(0));
    analogSignal[SOUND_PROTECTION_RP2] = apparatusSound(10, traction_protection != nullptr, traction_protection && traction_protection->isRPTrip(1));
    analogSignal[SOUND_PROTECTION_RP3] = apparatusSound(11, traction_protection != nullptr, traction_protection && traction_protection->isRPTrip(2));
    analogSignal[SOUND_PROTECTION_RP4] = apparatusSound(12, traction_protection != nullptr, traction_protection && traction_protection->isRPTrip(3));
    analogSignal[SOUND_PROTECTION_BRD61] = apparatusSound(13, traction_protection != nullptr, traction_protection && traction_protection->isBRDTrip(0));
    analogSignal[SOUND_PROTECTION_BRD62] = apparatusSound(14, traction_protection != nullptr, traction_protection && traction_protection->isBRDTrip(1));
    analogSignal[SOUND_PROTECTION_RZ88] = apparatusSound(15, traction_protection != nullptr, traction_protection && traction_protection->isGroundTrip());

    // Latched protections in this section; not the remote summary or commands.
    analogSignal[SOUND_PROTECTION_RPT1] = apparatusSound(16, true, rpt_trip[0]);
    analogSignal[SOUND_PROTECTION_RPT2] = apparatusSound(17, true, rpt_trip[1]);
    analogSignal[SOUND_PROTECTION_RPT3] = apparatusSound(18, true, rpt_trip[2]);
    analogSignal[SOUND_PROTECTION_RPT4] = apparatusSound(19, true, rpt_trip[3]);
    analogSignal[SOUND_PROTECTION_RTV1] = apparatusSound(20, true, rtv1_trip);
    analogSignal[SOUND_PROTECTION_RTV2] = apparatusSound(21, true, rtv2_trip);
    // Actual cooling circuit contacts, independent of motor audio.
    analogSignal[SOUND_CONTACTOR129] = apparatusSound(22, transformer_cooling_control != nullptr, transformer_cooling_control && transformer_cooling_control->isContactor129Closed());
    analogSignal[SOUND_CONTACTOR130] = apparatusSound(23, transformer_cooling_control != nullptr, transformer_cooling_control && transformer_cooling_control->isContactor130Closed());
    analogSignal[SOUND_CONTACTOR133] = apparatusSound(24, transformer_cooling_control != nullptr, transformer_cooling_control && transformer_cooling_control->isContactor133Closed());
    analogSignal[SOUND_RELAY247] = apparatusSound(25, transformer_cooling_control != nullptr, transformer_cooling_control && transformer_cooling_control->isRelay247Energized());

    // Shadow KLUB must not issue misleading audible warnings.
    // Do not expose accumulated events before authority/lifecycle validation.
    analogSignal[SOUND_KLUB_ON] = 0.0f;
    analogSignal[SOUND_KLUB_BUTTONS] = 0.0f;

    // Native pneumatic events and actual atmospheric flow.
    analogSignal[SOUND_ANGLECOCK_FL_FWD_OPEN_SOUND] = anglecock_fl_fwd ? anglecock_fl_fwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_FL_FWD_CLOSE_SOUND] = anglecock_fl_fwd ? anglecock_fl_fwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_FL_FWD_DRAIN_FLOW_SOUND] = anglecock_fl_fwd ? anglecock_fl_fwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_FL_FWD_CONNECT_SOUND] = hose_fl_fwd ? hose_fl_fwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_FL_FWD_DISCONNECT_SOUND] = hose_fl_fwd ? hose_fl_fwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_FL_FWD_PIPE_DRAIN_FLOW_SOUND] = hose_fl_fwd ? hose_fl_fwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_FL_BWD_OPEN_SOUND] = anglecock_fl_bwd ? anglecock_fl_bwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_FL_BWD_CLOSE_SOUND] = anglecock_fl_bwd ? anglecock_fl_bwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_FL_BWD_DRAIN_FLOW_SOUND] = anglecock_fl_bwd ? anglecock_fl_bwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_FL_BWD_CONNECT_SOUND] = hose_fl_bwd ? hose_fl_bwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_FL_BWD_DISCONNECT_SOUND] = hose_fl_bwd ? hose_fl_bwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_FL_BWD_PIPE_DRAIN_FLOW_SOUND] = hose_fl_bwd ? hose_fl_bwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BP_FWD_OPEN_SOUND] = anglecock_bp_fwd ? anglecock_bp_fwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BP_FWD_CLOSE_SOUND] = anglecock_bp_fwd ? anglecock_bp_fwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BP_FWD_DRAIN_FLOW_SOUND] = anglecock_bp_fwd ? anglecock_bp_fwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BP_FWD_CONNECT_SOUND] = hose_bp_fwd ? hose_bp_fwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BP_FWD_DISCONNECT_SOUND] = hose_bp_fwd ? hose_bp_fwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BP_FWD_PIPE_DRAIN_FLOW_SOUND] = hose_bp_fwd ? hose_bp_fwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BP_BWD_OPEN_SOUND] = anglecock_bp_bwd ? anglecock_bp_bwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BP_BWD_CLOSE_SOUND] = anglecock_bp_bwd ? anglecock_bp_bwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BP_BWD_DRAIN_FLOW_SOUND] = anglecock_bp_bwd ? anglecock_bp_bwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BP_BWD_CONNECT_SOUND] = hose_bp_bwd ? hose_bp_bwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BP_BWD_DISCONNECT_SOUND] = hose_bp_bwd ? hose_bp_bwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BP_BWD_PIPE_DRAIN_FLOW_SOUND] = hose_bp_bwd ? hose_bp_bwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_IL_BWD_OPEN_SOUND] = anglecock_il_bwd ? anglecock_il_bwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_IL_BWD_CLOSE_SOUND] = anglecock_il_bwd ? anglecock_il_bwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_IL_BWD_DRAIN_FLOW_SOUND] = anglecock_il_bwd ? anglecock_il_bwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_IL_BWD_CONNECT_SOUND] = hose_il_bwd ? hose_il_bwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_IL_BWD_DISCONNECT_SOUND] = hose_il_bwd ? hose_il_bwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_IL_BWD_PIPE_DRAIN_FLOW_SOUND] = hose_il_bwd ? hose_il_bwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BC_FWD_OPEN_SOUND] = anglecock_bc_fwd ? anglecock_bc_fwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BC_FWD_CLOSE_SOUND] = anglecock_bc_fwd ? anglecock_bc_fwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BC_FWD_DRAIN_FLOW_SOUND] = anglecock_bc_fwd ? anglecock_bc_fwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BC_FWD_CONNECT_SOUND] = hose_bc_fwd ? hose_bc_fwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BC_FWD_DISCONNECT_SOUND] = hose_bc_fwd ? hose_bc_fwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BC_FWD_PIPE_DRAIN_FLOW_SOUND] = hose_bc_fwd ? hose_bc_fwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BC_BWD_OPEN_SOUND] = anglecock_bc_bwd ? anglecock_bc_bwd->getSoundSignal(PneumoAngleCock::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BC_BWD_CLOSE_SOUND] = anglecock_bc_bwd ? anglecock_bc_bwd->getSoundSignal(PneumoAngleCock::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_ANGLECOCK_BC_BWD_DRAIN_FLOW_SOUND] = anglecock_bc_bwd ? anglecock_bc_bwd->getSoundSignal(PneumoAngleCock::DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BC_BWD_CONNECT_SOUND] = hose_bc_bwd ? hose_bc_bwd->getSoundSignal(PneumoHose::CONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BC_BWD_DISCONNECT_SOUND] = hose_bc_bwd ? hose_bc_bwd->getSoundSignal(PneumoHose::DISCONNECT_SOUND) : 0.0f;
    analogSignal[SOUND_HOSE_BC_BWD_PIPE_DRAIN_FLOW_SOUND] = hose_bc_bwd ? hose_bc_bwd->getSoundSignal(PneumoHose::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_VALVE_VZ104_OPEN_SOUND] = valve_vz104 ? valve_vz104->getSoundSignal(PneumoElectroValve::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_VALVE_VZ104_CLOSE_SOUND] = valve_vz104 ? valve_vz104->getSoundSignal(PneumoElectroValve::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_VALVE_VZ104_DRAIN_FLOW_SOUND] = valve_vz104 ? valve_vz104->getSoundSignal(PneumoElectroValve::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_VALVE_KEP6_OPEN_SOUND] = valve_kep6 ? valve_kep6->getSoundSignal(PneumoElectroValve::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_VALVE_KEP6_CLOSE_SOUND] = valve_kep6 ? valve_kep6->getSoundSignal(PneumoElectroValve::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_VALVE_KEP6_DRAIN_FLOW_SOUND] = valve_kep6 ? valve_kep6->getSoundSignal(PneumoElectroValve::PIPE_DRAIN_FLOW_SOUND) : 0.0f;

    analogSignal[SOUND_SHUTOFF_PANT_OPEN_SOUND] = shutoff_pant ? shutoff_pant->getSoundSignal(PneumoShutoffValve::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_PANT_CLOSE_SOUND] = shutoff_pant ? shutoff_pant->getSoundSignal(PneumoShutoffValve::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_PANT_DRAIN_FLOW_SOUND] = shutoff_pant ? shutoff_pant->getSoundSignal(PneumoShutoffValve::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_AD_BP_OPEN_SOUND] = shutoff_ad_bp ? shutoff_ad_bp->getSoundSignal(PneumoShutoffValve::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_AD_BP_CLOSE_SOUND] = shutoff_ad_bp ? shutoff_ad_bp->getSoundSignal(PneumoShutoffValve::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_AD_BP_DRAIN_FLOW_SOUND] = shutoff_ad_bp ? shutoff_ad_bp->getSoundSignal(PneumoShutoffValve::PIPE_DRAIN_FLOW_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_AD_IL_OPEN_SOUND] = shutoff_ad_il ? shutoff_ad_il->getSoundSignal(PneumoShutoffValve::OPEN_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_AD_IL_CLOSE_SOUND] = shutoff_ad_il ? shutoff_ad_il->getSoundSignal(PneumoShutoffValve::CLOSE_SOUND) : 0.0f;
    analogSignal[SOUND_SHUTOFF_AD_IL_DRAIN_FLOW_SOUND] = shutoff_ad_il ? shutoff_ad_il->getSoundSignal(PneumoShutoffValve::PIPE_DRAIN_FLOW_SOUND) : 0.0f;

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
    // Recover atmospheric exhaust from the native relay flow balance.
    const float relay_exhaust = bc_pressure_relay ? vl80_audio::relayExhaustGain(
        bc_pressure_relay->getFLflow(), bc_pressure_relay->getPipeFlow()) : 0.0f;
    analogSignal[SOUND_BC_RELAY_EXHAUST] = sound_state_t::createSoundSignal(
        relay_exhaust > 0.0f, relay_exhaust, 1.0f);

    // Звуки в движении
    double Vkmh = abs(velocity) * Physics::kmh;

    // EP1M native speed bands, adapted to four actual VL80S motors.
    bool is_motors_On = false;
    for (auto *ted : traction_motor)
        if (ted && qAbs(ted->getAncorCurrent()) >= 100.0)
            is_motors_On = true;
    analogSignal[SOUND_TED_4_6] = sound_state_t::createSoundSignal((Vkmh > 0.5) && (Vkmh <=6) && is_motors_On, Vkmh / 4.0, 0.5f + Vkmh / 10.0);
    analogSignal[SOUND_TED_6_8] = sound_state_t::createSoundSignal((Vkmh > 6) && (Vkmh <=8) && is_motors_On);
    analogSignal[SOUND_TED_8_10] = sound_state_t::createSoundSignal((Vkmh > 8) && (Vkmh <=10) && is_motors_On);
    analogSignal[SOUND_TED_10_12] = sound_state_t::createSoundSignal((Vkmh > 10) && (Vkmh <=12) && is_motors_On);
    analogSignal[SOUND_TED_12_14] = sound_state_t::createSoundSignal((Vkmh > 12) && (Vkmh <=14) && is_motors_On);
    analogSignal[SOUND_TED_14_16] = sound_state_t::createSoundSignal((Vkmh > 14) && (Vkmh <=16) && is_motors_On);
    analogSignal[SOUND_TED_16_18] = sound_state_t::createSoundSignal((Vkmh > 16) && (Vkmh <=18) && is_motors_On);
    analogSignal[SOUND_TED_18_20] = sound_state_t::createSoundSignal((Vkmh > 18) && (Vkmh <=20) && is_motors_On);
    analogSignal[SOUND_TED_20_22] = sound_state_t::createSoundSignal((Vkmh > 20) && (Vkmh <=22) && is_motors_On);
    analogSignal[SOUND_TED_22_24] = sound_state_t::createSoundSignal((Vkmh > 22) && (Vkmh <=24) && is_motors_On);
    analogSignal[SOUND_TED_24_26] = sound_state_t::createSoundSignal((Vkmh > 24) && (Vkmh <=26) && is_motors_On);
    analogSignal[SOUND_TED_26_28] = sound_state_t::createSoundSignal((Vkmh > 26) && (Vkmh <=28) && is_motors_On);
    analogSignal[SOUND_TED_28_30] = sound_state_t::createSoundSignal((Vkmh > 28) && (Vkmh <=30) && is_motors_On);
    analogSignal[SOUND_TED_30_32] = sound_state_t::createSoundSignal((Vkmh > 30) && (Vkmh <=32) && is_motors_On);
    analogSignal[SOUND_TED_32_34] = sound_state_t::createSoundSignal((Vkmh > 32) && (Vkmh <=34) && is_motors_On);
    analogSignal[SOUND_TED_34_36] = sound_state_t::createSoundSignal((Vkmh > 34) && (Vkmh <=36) && is_motors_On);
    analogSignal[SOUND_TED_36_38] = sound_state_t::createSoundSignal((Vkmh > 36) && (Vkmh <=38) && is_motors_On);
    analogSignal[SOUND_TED_38_40] = sound_state_t::createSoundSignal((Vkmh > 38) && (Vkmh <=40) && is_motors_On);
    analogSignal[SOUND_TED_40_42] = sound_state_t::createSoundSignal((Vkmh > 40) && (Vkmh <=42) && is_motors_On);
    analogSignal[SOUND_TED_42_44] = sound_state_t::createSoundSignal((Vkmh > 42) && (Vkmh <=44) && is_motors_On);
    analogSignal[SOUND_TED_44_46] = sound_state_t::createSoundSignal((Vkmh > 44) && (Vkmh <=46) && is_motors_On);
    analogSignal[SOUND_TED_46_48] = sound_state_t::createSoundSignal((Vkmh > 46) && (Vkmh <=48) && is_motors_On);
    analogSignal[SOUND_TED_48_50] = sound_state_t::createSoundSignal((Vkmh > 48) && (Vkmh <=50) && is_motors_On);
    analogSignal[SOUND_TED_50_52] = sound_state_t::createSoundSignal((Vkmh > 50) && (Vkmh <=52) && is_motors_On);
    analogSignal[SOUND_TED_52_54] = sound_state_t::createSoundSignal((Vkmh > 52) && (Vkmh <=54) && is_motors_On);
    analogSignal[SOUND_TED_54_56] = sound_state_t::createSoundSignal((Vkmh > 54) && (Vkmh <=56) && is_motors_On);
    analogSignal[SOUND_TED_56_58] = sound_state_t::createSoundSignal((Vkmh > 56) && (Vkmh <=58) && is_motors_On);
    analogSignal[SOUND_TED_58_60] = sound_state_t::createSoundSignal((Vkmh > 58) && (Vkmh <=60) && is_motors_On);
    analogSignal[SOUND_TED_60_62] = sound_state_t::createSoundSignal((Vkmh > 60) && (Vkmh <=62) && is_motors_On);
    analogSignal[SOUND_TED_62_64] = sound_state_t::createSoundSignal((Vkmh > 62) && (Vkmh <=64) && is_motors_On);
    analogSignal[SOUND_TED_64_66] = sound_state_t::createSoundSignal((Vkmh > 64) && (Vkmh <=66) && is_motors_On);
    analogSignal[SOUND_TED_66_68] = sound_state_t::createSoundSignal((Vkmh > 66) && (Vkmh <=68) && is_motors_On);
    analogSignal[SOUND_TED_68_70] = sound_state_t::createSoundSignal((Vkmh > 68) && (Vkmh <=70) && is_motors_On);
    analogSignal[SOUND_TED_70_72] = sound_state_t::createSoundSignal((Vkmh > 70) && (Vkmh <=72) && is_motors_On);
    analogSignal[SOUND_TED_72_74] = sound_state_t::createSoundSignal((Vkmh > 72) && (Vkmh <=74) && is_motors_On);
    analogSignal[SOUND_TED_74_76] = sound_state_t::createSoundSignal((Vkmh > 74) && (Vkmh <=76) && is_motors_On);
    analogSignal[SOUND_TED_76_78] = sound_state_t::createSoundSignal((Vkmh > 76) && (Vkmh <=78) && is_motors_On);
    analogSignal[SOUND_TED_78_80] = sound_state_t::createSoundSignal((Vkmh > 78) && (Vkmh <=80) && is_motors_On);
    analogSignal[SOUND_TED_80_82] = sound_state_t::createSoundSignal((Vkmh > 80) && (Vkmh <=82) && is_motors_On);
    analogSignal[SOUND_TED_82_84] = sound_state_t::createSoundSignal((Vkmh > 82) && (Vkmh <=84) && is_motors_On);
    analogSignal[SOUND_TED_84_86] = sound_state_t::createSoundSignal((Vkmh > 84) && (Vkmh <=86) && is_motors_On);
    analogSignal[SOUND_TED_86_88] = sound_state_t::createSoundSignal((Vkmh > 86) && (Vkmh <=88) && is_motors_On);
    analogSignal[SOUND_TED_88_90] = sound_state_t::createSoundSignal((Vkmh > 88) && (Vkmh <=90) && is_motors_On);
    analogSignal[SOUND_TED_90_92] = sound_state_t::createSoundSignal((Vkmh > 90) && (Vkmh <=92) && is_motors_On);
    analogSignal[SOUND_TED_92_94] = sound_state_t::createSoundSignal((Vkmh > 92) && (Vkmh <=94) && is_motors_On);
    analogSignal[SOUND_TED_94_96] = sound_state_t::createSoundSignal((Vkmh > 94) && (Vkmh <=96) && is_motors_On);
    analogSignal[SOUND_TED_96_98] = sound_state_t::createSoundSignal((Vkmh > 96) && (Vkmh <=98) && is_motors_On);
    analogSignal[SOUND_TED_98_100] = sound_state_t::createSoundSignal((Vkmh > 98) && (Vkmh <=100) && is_motors_On);
    analogSignal[SOUND_TED_100_102] = sound_state_t::createSoundSignal((Vkmh > 100) && (Vkmh <=102) && is_motors_On);
    analogSignal[SOUND_TED_102_104] = sound_state_t::createSoundSignal((Vkmh > 102) && (Vkmh <=104) && is_motors_On);
    analogSignal[SOUND_TED_104_106] = sound_state_t::createSoundSignal((Vkmh > 104) && (Vkmh <=106) && is_motors_On);
    analogSignal[SOUND_TED_106_108] = sound_state_t::createSoundSignal((Vkmh > 106) && (Vkmh <=108) && is_motors_On);
    analogSignal[SOUND_TED_108_110] = sound_state_t::createSoundSignal((Vkmh > 108) && (Vkmh <=110) && is_motors_On);
    analogSignal[SOUND_TED_110_112] = sound_state_t::createSoundSignal((Vkmh > 110) && (Vkmh <=112) && is_motors_On);
    analogSignal[SOUND_TED_112_114] = sound_state_t::createSoundSignal((Vkmh > 112) && (Vkmh <=114) && is_motors_On);
    analogSignal[SOUND_TED_114_116] = sound_state_t::createSoundSignal((Vkmh > 114) && (Vkmh <=116) && is_motors_On);
    analogSignal[SOUND_TED_116_118] = sound_state_t::createSoundSignal((Vkmh > 116) && (Vkmh <=118) && is_motors_On);
    analogSignal[SOUND_TED_118_120] = sound_state_t::createSoundSignal((Vkmh > 118) && (Vkmh <=120) && is_motors_On);
    analogSignal[SOUND_TED_120_122] = sound_state_t::createSoundSignal((Vkmh > 120) && (Vkmh <=122) && is_motors_On);
    analogSignal[SOUND_TED_122_124] = sound_state_t::createSoundSignal((Vkmh > 122) && (Vkmh <=124) && is_motors_On);
    analogSignal[SOUND_TED_124_126] = sound_state_t::createSoundSignal((Vkmh > 124) && (Vkmh <=126) && is_motors_On);
    analogSignal[SOUND_TED_126_128] = sound_state_t::createSoundSignal((Vkmh > 126) && (Vkmh <=128) && is_motors_On);
    analogSignal[SOUND_TED_128_130] = sound_state_t::createSoundSignal((Vkmh > 128) && (Vkmh <=130) && is_motors_On);
    analogSignal[SOUND_TED_130_132] = sound_state_t::createSoundSignal((Vkmh > 130) && (Vkmh <=132) && is_motors_On);
    analogSignal[SOUND_TED_132_134] = sound_state_t::createSoundSignal((Vkmh > 132) && (Vkmh <=134) && is_motors_On);
    analogSignal[SOUND_TED_134_136] = sound_state_t::createSoundSignal((Vkmh > 134) && (Vkmh <=136) && is_motors_On);
    analogSignal[SOUND_TED_136_138] = sound_state_t::createSoundSignal((Vkmh > 136) && (Vkmh <=138) && is_motors_On);
    analogSignal[SOUND_TED_138_140] = sound_state_t::createSoundSignal((Vkmh > 138) && is_motors_On);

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

    // Independent wheel clatter, including coasting and reverse travel.
    const int clatter = wheel_clatter_band.observe(Vkmh);
    for (int i = 0; i < vl80_audio::WheelClatterBand::count; ++i)
        analogSignal[SOUND_CLATTER_5_10 + i] =
            sound_state_t::createSoundSignal(clatter == i);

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
    // Continuous drive audio, independent of completed position events.
    analogSignal[SOUND_EKG_DRIVE_LOOP] = sound_state_t::createSoundSignal(
        main_controller && main_controller->isDriveMoving());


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
    analogSignal[SOUND_OIL_PUMP] = oil_pump ? oil_pump->getSoundSignal() : 0.0f;
    // Actual motor supply transitions; retain native rotor-speed LOOP.
    oil_pump_sound_edges.observe(oil_pump != nullptr, oil_pump && oil_pump->isPowered());
    analogSignal[SOUND_OIL_PUMP_START] = oil_pump_sound_edges.startSignal();
    analogSignal[SOUND_OIL_PUMP_STOP] = oil_pump_sound_edges.stopSignal();

    // KB-1V: actual supplied voltage and input-shaft speed, not tumbler state.
    const bool aux_available = aux_compr && aux_compr_motor;
    const double aux_omega = aux_available ? std::abs(aux_compr->getOmega()) : 0.0;
    const bool aux_valid = aux_available && std::isfinite(aux_omega) &&
                           std::isfinite(aux_compressor_sound_voltage);
    aux_compressor_sound_edges.observe(aux_valid, aux_compressor_sound_voltage > 1.0);
    analogSignal[SOUND_AUX_COMPR_START] = aux_compressor_sound_edges.startSignal();
    // Provisional acoustic reference only: no change to physical parameters.
    constexpr double aux_sound_reference_omega = 100.0;
    analogSignal[SOUND_AUX_COMPR_LOOP] = sound_state_t::createSoundSignal(
        aux_valid && aux_omega > 5.0, 0.999f,
        aux_valid ? static_cast<float>(std::clamp(aux_omega / aux_sound_reference_omega, 0.5, 1.5)) : 1.0f);
    analogSignal[SOUND_AUX_COMPR_STOP] = aux_compressor_sound_edges.stopSignal();

    // Shoe friction is independent of electrical braking and control commands.
    auto publishBrakeFriction = [this](size_t trolley, size_t axle, size_t id)
    {
        const auto *mech = brake_mech[trolley];
        const float gain = mech ? vl80_audio::brakeFrictionGain(
            mech->getBrakeTorque(0), wheel_omega[axle],
            mech->getBrakeTorque(1), wheel_omega[axle + 1]) : 0.0f;
        analogSignal[id] = sound_state_t::createSoundSignal(gain > 0.0f, gain, 1.0f);
    };
    publishBrakeFriction(TROLLEY_FWD, 0, SOUND_BRAKE_FRICTION_FWD);
    publishBrakeFriction(TROLLEY_BWD, 2, SOUND_BRAKE_FRICTION_BWD);

    // Independent bogie slide audio, using the largest axle speed deficit.
    auto publishWheelSlide = [this](size_t axle, size_t id)
    {
        const float gain = std::max(
            vl80_audio::wheelSlideGain(velocity, wheel_omega[axle], rk[axle]),
            vl80_audio::wheelSlideGain(velocity, wheel_omega[axle + 1], rk[axle + 1]));
        analogSignal[id] = sound_state_t::createSoundSignal(gain > 0.0f, gain, 1.0f);
    };
    publishWheelSlide(0, SOUND_WHEEL_SLIDE_FWD);
    publishWheelSlide(2, SOUND_WHEEL_SLIDE_BWD);

    // Q_a[0] is body; Q_a[1..4] are axle driving torques.
    auto publishWheelSpin = [this](size_t axle, size_t id)
    {
        const float gain = std::max(
            vl80_audio::wheelSpinGain(velocity, wheel_omega[axle], rk[axle], Q_a[axle + 1]),
            vl80_audio::wheelSpinGain(velocity, wheel_omega[axle + 1], rk[axle + 1], Q_a[axle + 2]));
        analogSignal[id] = sound_state_t::createSoundSignal(gain > 0.0f, gain, 1.0f);
    };
    publishWheelSpin(0, SOUND_WHEEL_SPIN_FWD);
    publishWheelSpin(2, SOUND_WHEEL_SPIN_BWD);

    auto publishCoupling = [this](size_t index, Coupling *device, size_t base)
    {
        auto &audio = coupling_sound[index];
        audio.observe(device != nullptr, device && device->isCoupled(),
                      device ? device->getCurrentForce() : 0.0,
                      device ? device->getCurrentShift() : 0.0);
        analogSignal[base] = audio.connectSignal();
        analogSignal[base + 1] = audio.disconnectSignal();
        analogSignal[base + 2] = audio.tensionSignal();
        analogSignal[base + 3] = audio.compressionSignal();
    };
    publishCoupling(0, coupling_fwd, SOUND_COUPLE_FWD);
    publishCoupling(1, coupling_bwd, SOUND_COUPLE_BWD);

    // START/STOP are independent event counters; retain existing LOOP signals.
    auto publishAuxPower = [this](size_t idx, bool available, bool powered,
                                  size_t start_id, size_t stop_id)
    {
        auto &audio = auxiliary_power_sound[idx];
        audio.observe(available, powered);
        analogSignal[start_id] = audio.startSignal();
        analogSignal[stop_id] = audio.stopSignal();
    };
    publishAuxPower(0, motor_fans[FAN1_IDX] != nullptr,
                    motor_fans[FAN1_IDX] && motor_fans[FAN1_IDX]->isPowered(),
                    SOUND_FAN1_START, SOUND_FAN1_STOP);
    publishAuxPower(1, motor_fans[FAN2_IDX] != nullptr,
                    motor_fans[FAN2_IDX] && motor_fans[FAN2_IDX]->isPowered(),
                    SOUND_FAN2_START, SOUND_FAN2_STOP);
    publishAuxPower(2, motor_fans[FAN3_IDX] != nullptr,
                    motor_fans[FAN3_IDX] && motor_fans[FAN3_IDX]->isPowered(),
                    SOUND_FAN3_START, SOUND_FAN3_STOP);
    publishAuxPower(3, motor_fans[FAN4_IDX] != nullptr,
                    motor_fans[FAN4_IDX] && motor_fans[FAN4_IDX]->isPowered(),
                    SOUND_FAN4_START, SOUND_FAN4_STOP);
    publishAuxPower(4, motor_compressor != nullptr,
                    motor_compressor && motor_compressor->isPowered(),
                    SOUND_COMPR_START, SOUND_COMPR_STOP);
    publishAuxPower(5, phase_splitter != nullptr,
                    phase_splitter && phase_splitter->isPowered(),
                    SOUND_PHASESPLITTER_START, SOUND_PHASESPLITTER_STOP);


}
