#include "vl80s.h"
#include <vl80-controls.h>
#include <vl80-sme-signals.h>
#include <automatic-train-stop.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

bool VL80s::isIOControlEnabled() const { return native_controls_ready; }
bool VL80s::isNativeControlInputsActive() const { return native_controls_ready; }

float VL80s::controlValue(int id, float fallback) const
{
    if (!native_controls_ready || vc_inputs.size() <= CAB1)
        return fallback;

    // Отсутствующий ID отличается от зарегистрированного нулевого значения.
    if (!vc_inputs.contains(CAB1, id))
        return fallback;

    const float value = vc_inputs.getValue(CAB1, id);
    return std::isfinite(value) ? value : fallback;
}

bool VL80s::controlBool(int id, bool fallback) const
{
    return controlValue(id, fallback ? 1.0f : 0.0f) > 0.5f;
}

// Общие входы относятся к секции, а не к активной кабине.
// Недостоверная команда не изменяет предыдущую уставку крана.
void VL80s::applyAnglecockControls()
{
    if (!native_controls_ready || vc_inputs.size() != 2)
        return;

    const auto apply = [this](int id, PneumoAngleCock *cock)
    {
        if (!vc_inputs.contains(COMMON, id) || vc_inputs.contains(CAB1, id))
            return;
        const float value = vc_inputs.getValue(COMMON, id);
        if (!std::isfinite(value))
            return;
        if (value > 0.5f)
            cock->open();
        else
            cock->close();
    };
    apply(CTRL_ANGLECOCK_BP_FWD, anglecock_bp_fwd);
    apply(CTRL_ANGLECOCK_BP_BWD, anglecock_bp_bwd);
    apply(CTRL_ANGLECOCK_FL_FWD, anglecock_fl_fwd);
    apply(CTRL_ANGLECOCK_FL_BWD, anglecock_fl_bwd);
    apply(CTRL_ANGLECOCK_BC_FWD, anglecock_bc_fwd);
    apply(CTRL_ANGLECOCK_BC_BWD, anglecock_bc_bwd);
    // Импульсная магистраль имеет только задний концевой кран.
    apply(CTRL_ANGLECOCK_IL_BWD, anglecock_il_bwd);
}

// У разобщительных кранов isOpened() возвращает состояние Trigger,
// поэтому начальную команду можно брать непосредственно из оборудования.
void VL80s::initShutoffControls()
{
    const bool bp_open = shutoff_ad_bp->isOpened();
    const bool il_open = shutoff_ad_il->isOpened();
    // Единый Toggle не способен представить два разных положения.
    // Не публикуем фиктивное значение и не изменяем ни один кран.
    if (bp_open != il_open)
        throw std::runtime_error(bp_open
            ? "VL80 COMMON 191 startup mismatch: KN8/KN20 pair: AD-BP open, AD-IL closed"
            : "VL80 COMMON 191 startup mismatch: KN8/KN20 pair: AD-BP closed, AD-IL open");

    initClientInputSignal(COMMON, CTRL_SHUTOFF_PANT, shutoff_pant->isOpened() ? 1.0f : 0.0f);
    initClientInputSignal(COMMON, CTRL_SHUTOFF_AD_PAIR, bp_open ? 1.0f : 0.0f);
}

void VL80s::applyShutoffControls()
{
    if (!native_controls_ready || vc_inputs.size() != 2)
        return;

    // Один валидированный вход управляет всей группой; при ошибке
    // не меняем ни один из исполнительных аппаратов.
    const auto apply = [this](int id, PneumoShutoffValve *first, PneumoShutoffValve *second = nullptr)
    {
        if (!vc_inputs.contains(COMMON, id) || vc_inputs.contains(CAB1, id))
            return;
        const float value = vc_inputs.getValue(COMMON, id);
        if (!std::isfinite(value))
            return;
        const bool open = value > 0.5f;
        if (open)
        {
            first->open();
            if (second) second->open();
        }
        else
        {
            first->close();
            if (second) second->close();
        }
    };
    apply(CTRL_SHUTOFF_PANT, shutoff_pant);
    apply(CTRL_SHUTOFF_AD_PAIR, shutoff_ad_bp, shutoff_ad_il);
}

// 164/165 — команды, а не физическое положение рычага (getRodState: 0..4).
// При запуске ни кнопка сброса, ни кнопка расцепления не удерживаются.
void VL80s::initOperatingRodControls()
{
    initClientInputSignal(COMMON, CTRL_OPER_ROD_FWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_OPER_ROD_BWD, 1.0f);
}

int VL80s::operatingRodCommand(int id) const
{
    // Невалидная команда трактуется как отпускание, а не как удержание
    // расцепления (удержание может фиксировать рычаг и обходить натяжение).
    if (!native_controls_ready || vc_inputs.size() != 2
        || !vc_inputs.contains(COMMON, id) || vc_inputs.contains(CAB1, id))
        return 1;
    const float value = vc_inputs.getValue(COMMON, id);
    if (value == 0.0f) return 0;
    if (value == 2.0f) return 2;
    return 1; // Нейтраль, включая NaN/Inf, дробные и вне диапазона.
}

// Команда рукава не является фактическим состоянием соединения.
// Начальное соединение по-прежнему определяется штатной топологией.
void VL80s::initHoseControls()
{
    initClientInputSignal(COMMON, CTRL_HOSE_BP_FWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_HOSE_BP_BWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_HOSE_FL_FWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_HOSE_FL_BWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_HOSE_BC_FWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_HOSE_BC_BWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_HOSE_IL_BWD, 1.0f);
}

int VL80s::hoseCommand(int id) const
{
    // Только точные команды 0/2; отсутствующий, конфликтный или
    // недостоверный вход означает нейтраль (отпускание).
    if (!native_controls_ready || vc_inputs.size() != 2
        || !vc_inputs.contains(COMMON, id) || vc_inputs.contains(CAB1, id))
        return 1;
    const float value = vc_inputs.getValue(COMMON, id);
    if (value == 0.0f) return 0;
    if (value == 2.0f) return 2;
    return 1;
}

void VL80s::applyHoseControl(int id, PneumoHose *hose)
{
    // Вызывать непосредственно перед шагом данного рукава:
    // upstream preStep потребляет накопленные команды соединения/разъединения.
    hose->setControl(nullptr);
    hose->setExternalState(hoseCommand(id));
}

void VL80s::stepControls(const double &t, const double &dt)
{
    (void)t;
    (void)dt;

    if (!isIOControlEnabled())
        return;

    applyAnglecockControls();
    applyShutoffControls();

    // Щиток 228 — кнопки без фиксации.
    shield_228->setButtonState(Shield_228::TUMBLER_SAND, controlBool(CTRL_SAND_BUTTON));
    shield_228->setButtonState(Shield_228::TUMBLER_SVISTOK, controlBool(CTRL_WHISTLE_BUTTON));
    shield_228->setButtonState(Shield_228::TUMBLER_TIFON, controlBool(CTRL_TIFON_BUTTON));

    // Щиток 223
    shield_223->setTumblerState(Shield_223::TUMBLER_PANTS, controlBool(CTRL_TUMBLER_PNT));
    shield_223->setTumblerState(Shield_223::TUMBLER_PANT_FWD, controlBool(CTRL_TUMBLER_PNT1));
    shield_223->setTumblerState(Shield_223::TUMBLER_PANT_BWD, controlBool(CTRL_TUMBLER_PNT2));
    shield_223->setTumblerState(Shield_223::TUMBLER_GV_OFF, controlBool(CTRL_MAIN_SWITCH_ON));
    shield_223->setTumblerState(Shield_223::TUMBLER_GV_ON, controlBool(CTRL_RETURN_PROTECTION));
    shield_223->setTumblerState(Shield_223::TUMBLER_CTRL_CIRCUIT, controlBool(CTRL_TUMBLER_CU));
    shield_223->setTumblerState(Shield_223::TUMBLER_SPOT_LIGHT, controlBool(CTRL_TUMBLER_SPOT_LOW));
    shield_223->setTumblerState(Shield_223::TUMBLER_SPOT_LIGHT_BRIGHT, controlBool(CTRL_TUMBLER_SPOT_HIGH));

    // Щиток 224
    shield_224->setTumblerState(Shield_224::TUMBLER_AUX_MASHINES, controlBool(CTRL_TUMBLER_AUX_MACHINES));
    shield_224->setTumblerState(Shield_224::TUMBLER_PHASE_SPLITTER, controlBool(CTRL_TUMBLER_FR));
    shield_224->setTumblerState(Shield_224::TUMBLER_COMPRESSORS, controlBool(CTRL_TUMBLER_MK));
    shield_224->setTumblerState(Shield_224::TUMBLER_FAN1, controlBool(CTRL_TUMBLER_MV1));
    shield_224->setTumblerState(Shield_224::TUMBLER_FAN2, controlBool(CTRL_TUMBLER_MV2));
    shield_224->setTumblerState(Shield_224::TUMBLER_FAN3, controlBool(CTRL_TUMBLER_MV3));
    shield_224->setTumblerState(Shield_224::TUMBLER_FAN4, controlBool(CTRL_TUMBLER_MV4));
    shield_224->setTumblerState(Shield_224::TUMBLER_SIGNAL_LIGHTS, controlBool(CTRL_SIGNAL_LIGHTS));
    shield_224->setTumblerState(Shield_224::TUMBLER_SAND_AUTO, controlBool(CTRL_TUMBLER_AUTOSAND));

    // Щиток 225
    shield_225->setTumblerState(Shield_225::TUMBLER_LOCO_SIGNALING, controlBool(CTRL_TUMBLER_LOCO_SIGNALING));
    shield_225->setTumblerState(Shield_225::TUMBLER_CHECK_ALSN, controlBool(CTRL_TUMBLER_P_ALSN_CHECK));
    shield_225->setTumblerState(Shield_225::TUMBLER_TAILLIGHT_RIGHT, controlBool(CTRL_TUMBLER_BUF_LIGHT_R));
    shield_225->setTumblerState(Shield_225::TUMBLER_TAILLIGHT_LEFT, controlBool(CTRL_TUMBLER_BUF_LIGHT_L));
    shield_225->setTumblerState(Shield_225::TUMBLER_GAUGES_LIGHT, controlBool(CTRL_TUMBLER_LIGHT_DEVICES));
    shield_225->setTumblerState(Shield_225::TUMBLER_BOGIE_LIGHT, controlBool(CTRL_TUMBLER_P_SHASSIS_LIGHT));
    shield_225->setTumblerState(Shield_225::TUMBLER_CAB_LIGHT_HIGH, controlBool(CTRL_TUMBLER_CAB_LIGHT_HIGH));
    shield_225->setTumblerState(Shield_225::TUMBLER_CAB_LIGHT_LOW, controlBool(CTRL_TUMBLER_CAB_LIGHT_LOW));
    shield_225->setTumblerState(Shield_225::TUMBLER_CAB_HEAT_2, controlBool(CTRL_TUMBLER_P_CAB_HEAT));
    shield_225->setTumblerState(Shield_225::TUMBLER_CAB_HEAT_3, controlBool(CTRL_TUMBLER_CAB_HEAT_3));
    shield_225->setTumblerState(Shield_225::TUMBLER_DOCS_LIGHT1, controlBool(CTRL_TUMBLER_DOCS_LIGHT1));
    shield_225->setTumblerState(Shield_225::TUMBLER_DOCS_LIGHT2, controlBool(CTRL_TUMBLER_DOCS_LIGHT2));
    shield_225->setTumblerState(Shield_225::TUMBLER_GREEN_LIGHT, controlBool(CTRL_TUMBLER_GREEN_LIGHT));
    shield_225->setTumblerState(Shield_225::TUMBLER_SVISTOK, controlBool(CTRL_TUMBLER_P_WHISTLE));
    shield_225->setTumblerState(Shield_225::TUMBLER_TIFON, controlBool(CTRL_TUMBLER_P_TIFON));

    // Щиток 227
    shield_227->setTumblerState(Shield_227::TUMBLER_AUX_COMPRESSOR, controlBool(CTRL_AUX_COMPRESSOR));

    // Щитки параллельной работы 226/227
    shield_226->setTumblerState(
        Shield_226::TUMBLER_COMPRESSOR,
        controlBool(CTRL_S226_COMPRESSOR, true));

    shield_226->setTumblerState(
        Shield_226::TUMBLER_FAN2,
        controlBool(CTRL_S226_FAN2, true));

    shield_226->setTumblerState(
        Shield_226::TUMBLER_FAN4,
        controlBool(CTRL_S226_FAN4, true));

    const bool s227_without_fr =
        controlBool(CTRL_S227_WITHOUT_PHASE_SPLITTER);

    const bool s227_with_fr =
        controlBool(CTRL_S227_PHASE_SPLITTER) &&
        !s227_without_fr;

    // Механическая блокировка: оба режима одновременно невозможны.
    // При конфликте приоритет получает аварийное положение «Без ФР».
    shield_227->setTumblerState(
        Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER,
        s227_without_fr);

    shield_227->setTumblerState(
        Shield_227::TUMBLER_PHASE_SPLITTER,
        s227_with_fr);

    shield_227->setTumblerState(
        Shield_227::TUMBLER_FAN1,
        controlBool(CTRL_S227_FAN1, true));

    shield_227->setTumblerState(
        Shield_227::TUMBLER_FAN3,
        controlBool(CTRL_S227_FAN3, true));

    shield_227->setTumblerState(
        Shield_227::TUMBLER_OILPUMP,
        controlBool(CTRL_S227_OILPUMP, true));

    shield_227->setTumblerState(
        Shield_227::TUMBLER_LOW_OIL_TEMPERATURE,
        controlBool(CTRL_S227_LOW_OIL_TEMPERATURE));

    // КМ-84: запрет СМЕ имеет приоритет до публикации состояния в stepSME.
    if ((sme_fwd->getSignal(SME_NO_REVERS_HANDLE) == 1.0) ||
        (sme_bwd->getSignal(SME_NO_REVERS_HANDLE) == 1.0))
    {
        if (km->isReversHandle())
        {
            km->setBrakeHandlePos(BRAKE_POS_0);
            km->setMainHandlePos(POS_0);
            km->setReversHandlePos(REVERS_POS_0);
            km->insertReversHandle(false);
        }
    }
    else
    {
        km->insertReversHandle(controlBool(CTRL_REVERS_INSERTION));
        km->setReversHandlePos(static_cast<int>(std::lround(std::clamp(controlValue(CTRL_REVERS_POSITION, 1.0f), 0.0f, 5.0f))));
        km->setMainHandlePos(static_cast<int>(std::lround(std::clamp(controlValue(CTRL_KM_MAIN_POSITION, 1.0f), 0.0f, 7.0f))));
        km->setBrakeHandleLevel(controlValue(CTRL_KM_BRAKE_SHAFT));
    }

    // ЭПК-150 и рукоятки бдительности
    epk->insertKey(controlBool(CTRL_EPK_INSERTION));
    epk->setKeyOn(controlBool(CTRL_KEY_EPK));

    rb_state = controlBool(CTRL_RB_BUTTON);
    rbp_state = controlBool(CTRL_RBP_BUTTON);
    rbs_state = controlBool(CTRL_RBS_BUTTON);

    // УБТ №367
    brake_lock->insertLockHandle(controlBool(CTRL_LOCK_367_INSERTION));
    brake_lock->setStateOn(brake_lock->isLockHandle() && controlBool(CTRL_BRAKE_LOCK_STATE));
    brake_lock->setCombineCranePosition(std::clamp(
        static_cast<int>(std::lround(std::clamp(controlValue(CTRL_COMBINE_KRAN, 0.0f), -1.0f, 1.0f))),
        -1, 1));

    // Кран 395
    brake_crane->setHandlePosition(std::clamp(
        static_cast<int>(std::lround(std::clamp(controlValue(
            CTRL_KRM_395,
            static_cast<float>(brake_crane->getHandlePosition())), 0.0f, 6.0f))),
        0, 6));

    // КВТ254: одна абсолютная ось; отрицательная зона = пружинный отпуск.
    const double kvt = std::clamp(static_cast<double>(controlValue(CTRL_KVT_254,
        static_cast<float>(loco_crane->getHandlePosition()))), -0.03, 1.0);
    loco_crane->release(kvt < 0.0);
    loco_crane->setHandlePosition(kvt);
}

void VL80s::initNativeControlInputs()
{
    native_controls_ready = false;
    if (native_control_schema == 0) return; // Явный старый профиль.
    // RRS v1.10.0-devel (89408787): Vehicle::initControlInputs создаёт CabinesNum + 1
    // слотов. У секции ВЛ80С одна кабина: [CAB1 = 0] принимает value1,
    // а последний слот [1] предназначен для общих входов value.
    // Поэтому для обоих профилей секции ожидаются ровно два слота.
    if (native_control_schema != 615 || vc_inputs.size() != 2)
        throw std::runtime_error("VL80 native schema/cab mismatch");
    const int required[] = {CTRL_TUMBLER_PNT, CTRL_TUMBLER_PNT1, CTRL_TUMBLER_PNT2, CTRL_MAIN_SWITCH_ON, CTRL_RETURN_PROTECTION, CTRL_TUMBLER_CU, CTRL_TUMBLER_SPOT_LOW, CTRL_TUMBLER_SPOT_HIGH, CTRL_TUMBLER_AUX_MACHINES, CTRL_TUMBLER_FR, CTRL_TUMBLER_MK, CTRL_TUMBLER_MV1, CTRL_TUMBLER_MV2, CTRL_TUMBLER_MV3, CTRL_TUMBLER_MV4, CTRL_SIGNAL_LIGHTS, CTRL_TUMBLER_AUTOSAND, CTRL_TUMBLER_LOCO_SIGNALING, CTRL_TUMBLER_P_ALSN_CHECK, CTRL_TUMBLER_BUF_LIGHT_R, CTRL_TUMBLER_BUF_LIGHT_L, CTRL_TUMBLER_LIGHT_DEVICES, CTRL_TUMBLER_P_SHASSIS_LIGHT, CTRL_TUMBLER_CAB_LIGHT_HIGH, CTRL_TUMBLER_CAB_LIGHT_LOW, CTRL_TUMBLER_P_CAB_HEAT, CTRL_TUMBLER_CAB_HEAT_3, CTRL_TUMBLER_DOCS_LIGHT1, CTRL_TUMBLER_DOCS_LIGHT2, CTRL_TUMBLER_GREEN_LIGHT, CTRL_REVERS_INSERTION, CTRL_REVERS_POSITION, CTRL_KM_MAIN_POSITION, CTRL_KM_BRAKE_SHAFT, CTRL_KRM_395, CTRL_KVT_254, CTRL_COMBINE_KRAN, CTRL_TUMBLER_P_WHISTLE, CTRL_TUMBLER_P_TIFON, CTRL_AUX_COMPRESSOR, CTRL_LOCK_367_INSERTION, CTRL_BRAKE_LOCK_STATE, CTRL_EPK_INSERTION, CTRL_KEY_EPK, CTRL_RB_BUTTON, CTRL_RBP_BUTTON, CTRL_RBS_BUTTON, CTRL_S226_COMPRESSOR, CTRL_S226_FAN2, CTRL_S226_FAN4, CTRL_S227_WITHOUT_PHASE_SPLITTER, CTRL_S227_PHASE_SPLITTER, CTRL_S227_FAN1, CTRL_S227_FAN3, CTRL_S227_OILPUMP, CTRL_S227_LOW_OIL_TEMPERATURE, CTRL_BRAKE_FORCE_SELECTOR, CTRL_SAND_BUTTON, CTRL_WHISTLE_BUTTON, CTRL_TIFON_BUTTON};
    for (int id : required)
        if (!vc_inputs.contains(CAB1, id) || vc_inputs.contains(COMMON, id))
            throw std::runtime_error("VL80 native CAB1 map incomplete or ambiguous");
    const int required_common[] = {CTRL_ANGLECOCK_BP_FWD, CTRL_ANGLECOCK_BP_BWD, CTRL_ANGLECOCK_FL_FWD, CTRL_ANGLECOCK_FL_BWD, CTRL_ANGLECOCK_BC_FWD, CTRL_ANGLECOCK_BC_BWD, CTRL_ANGLECOCK_IL_BWD, CTRL_SHUTOFF_PANT, CTRL_SHUTOFF_AD_PAIR, CTRL_OPER_ROD_FWD, CTRL_OPER_ROD_BWD, CTRL_HOSE_BP_FWD, CTRL_HOSE_BP_BWD, CTRL_HOSE_FL_FWD, CTRL_HOSE_FL_BWD, CTRL_HOSE_BC_FWD, CTRL_HOSE_BC_BWD, CTRL_HOSE_IL_BWD, CTRL_SME_FWD, CTRL_SME_BWD};
    for (int id : required_common)
        if (!vc_inputs.contains(COMMON, id) || vc_inputs.contains(CAB1, id)
            || !std::isfinite(vc_inputs.getValue(COMMON, id)))
            throw std::runtime_error("VL80 native COMMON map incomplete or ambiguous");
    initShutoffControls();
    initOperatingRodControls();
    initHoseControls();
    initClientInputSignal(COMMON, CTRL_SME_FWD, 1.0f);
    initClientInputSignal(COMMON, CTRL_SME_BWD, 1.0f);
    shield_223->setExternalControl(true);
    shield_224->setExternalControl(true);
    shield_225->setExternalControl(true);
    shield_226->setExternalControl(true);
    shield_227->setExternalControl(true);
    shield_228->setExternalControl(true);
    initClientInputSignal(CAB1, CTRL_SAND_BUTTON, 0.0f);
    initClientInputSignal(CAB1, CTRL_WHISTLE_BUTTON, 0.0f);
    initClientInputSignal(CAB1, CTRL_TIFON_BUTTON, 0.0f);
    initClientInputSignal(CAB1, CTRL_TUMBLER_PNT, shield_223->getTumblerPos(Shield_223::TUMBLER_PANTS));
    initClientInputSignal(CAB1, CTRL_TUMBLER_PNT1, shield_223->getTumblerPos(Shield_223::TUMBLER_PANT_FWD));
    initClientInputSignal(CAB1, CTRL_TUMBLER_PNT2, shield_223->getTumblerPos(Shield_223::TUMBLER_PANT_BWD));
    initClientInputSignal(CAB1, CTRL_MAIN_SWITCH_ON, shield_223->getTumblerPos(Shield_223::TUMBLER_GV_OFF));
    initClientInputSignal(CAB1, CTRL_RETURN_PROTECTION, shield_223->getTumblerPos(Shield_223::TUMBLER_GV_ON));
    initClientInputSignal(CAB1, CTRL_TUMBLER_CU, shield_223->getTumblerPos(Shield_223::TUMBLER_CTRL_CIRCUIT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_SPOT_LOW, shield_223->getTumblerPos(Shield_223::TUMBLER_SPOT_LIGHT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_SPOT_HIGH, shield_223->getTumblerPos(Shield_223::TUMBLER_SPOT_LIGHT_BRIGHT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_AUX_MACHINES, shield_224->getTumblerPos(Shield_224::TUMBLER_AUX_MASHINES));
    initClientInputSignal(CAB1, CTRL_TUMBLER_FR, shield_224->getTumblerPos(Shield_224::TUMBLER_PHASE_SPLITTER));
    initClientInputSignal(CAB1, CTRL_TUMBLER_MK, shield_224->getTumblerPos(Shield_224::TUMBLER_COMPRESSORS));
    initClientInputSignal(CAB1, CTRL_TUMBLER_MV1, shield_224->getTumblerPos(Shield_224::TUMBLER_FAN1));
    initClientInputSignal(CAB1, CTRL_TUMBLER_MV2, shield_224->getTumblerPos(Shield_224::TUMBLER_FAN2));
    initClientInputSignal(CAB1, CTRL_TUMBLER_MV3, shield_224->getTumblerPos(Shield_224::TUMBLER_FAN3));
    initClientInputSignal(CAB1, CTRL_TUMBLER_MV4, shield_224->getTumblerPos(Shield_224::TUMBLER_FAN4));
    initClientInputSignal(CAB1, CTRL_SIGNAL_LIGHTS, shield_224->getTumblerPos(Shield_224::TUMBLER_SIGNAL_LIGHTS));
    initClientInputSignal(CAB1, CTRL_TUMBLER_AUTOSAND, shield_224->getTumblerPos(Shield_224::TUMBLER_SAND_AUTO));
    initClientInputSignal(CAB1, CTRL_TUMBLER_LOCO_SIGNALING, shield_225->getTumblerPos(Shield_225::TUMBLER_LOCO_SIGNALING));
    initClientInputSignal(CAB1, CTRL_TUMBLER_P_ALSN_CHECK, shield_225->getTumblerPos(Shield_225::TUMBLER_CHECK_ALSN));
    initClientInputSignal(CAB1, CTRL_TUMBLER_BUF_LIGHT_R, shield_225->getTumblerPos(Shield_225::TUMBLER_TAILLIGHT_RIGHT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_BUF_LIGHT_L, shield_225->getTumblerPos(Shield_225::TUMBLER_TAILLIGHT_LEFT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_LIGHT_DEVICES, shield_225->getTumblerPos(Shield_225::TUMBLER_GAUGES_LIGHT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_P_SHASSIS_LIGHT, shield_225->getTumblerPos(Shield_225::TUMBLER_BOGIE_LIGHT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_CAB_LIGHT_HIGH, shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_LIGHT_HIGH));
    initClientInputSignal(CAB1, CTRL_TUMBLER_CAB_LIGHT_LOW, shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_LIGHT_LOW));
    initClientInputSignal(CAB1, CTRL_TUMBLER_P_CAB_HEAT, shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_HEAT_2));
    initClientInputSignal(CAB1, CTRL_TUMBLER_CAB_HEAT_3, shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_HEAT_3));
    initClientInputSignal(CAB1, CTRL_TUMBLER_DOCS_LIGHT1, shield_225->getTumblerPos(Shield_225::TUMBLER_DOCS_LIGHT1));
    initClientInputSignal(CAB1, CTRL_TUMBLER_DOCS_LIGHT2, shield_225->getTumblerPos(Shield_225::TUMBLER_DOCS_LIGHT2));
    initClientInputSignal(CAB1, CTRL_TUMBLER_GREEN_LIGHT, shield_225->getTumblerPos(Shield_225::TUMBLER_GREEN_LIGHT));
    initClientInputSignal(CAB1, CTRL_TUMBLER_P_WHISTLE, shield_225->getTumblerPos(Shield_225::TUMBLER_SVISTOK));
    initClientInputSignal(CAB1, CTRL_TUMBLER_P_TIFON, shield_225->getTumblerPos(Shield_225::TUMBLER_TIFON));
    initClientInputSignal(CAB1, CTRL_AUX_COMPRESSOR, shield_227->getTumblerPos(Shield_227::TUMBLER_AUX_COMPRESSOR));
    initClientInputSignal(CAB1, CTRL_S226_COMPRESSOR, shield_226->getTumblerPos(Shield_226::TUMBLER_COMPRESSOR));
    initClientInputSignal(CAB1, CTRL_S226_FAN2, shield_226->getTumblerPos(Shield_226::TUMBLER_FAN2));
    initClientInputSignal(CAB1, CTRL_S226_FAN4, shield_226->getTumblerPos(Shield_226::TUMBLER_FAN4));
    initClientInputSignal(CAB1, CTRL_S227_FAN1, shield_227->getTumblerPos(Shield_227::TUMBLER_FAN1));
    initClientInputSignal(CAB1, CTRL_S227_FAN3, shield_227->getTumblerPos(Shield_227::TUMBLER_FAN3));
    initClientInputSignal(CAB1, CTRL_S227_OILPUMP, shield_227->getTumblerPos(Shield_227::TUMBLER_OILPUMP));
    initClientInputSignal(CAB1, CTRL_S227_LOW_OIL_TEMPERATURE, shield_227->getTumblerPos(Shield_227::TUMBLER_LOW_OIL_TEMPERATURE));
    initClientInputSignal(CAB1, CTRL_S227_WITHOUT_PHASE_SPLITTER, shield_227->getTumblerPos(Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER));
    initClientInputSignal(CAB1, CTRL_S227_PHASE_SPLITTER, shield_227->getTumblerPos(Shield_227::TUMBLER_PHASE_SPLITTER));
    initClientInputSignal(CAB1, CTRL_REVERS_INSERTION, static_cast<float>(km->isReversHandle()));
    initClientInputSignal(CAB1, CTRL_REVERS_POSITION, static_cast<float>(km->getReversPositionIndex()));
    initClientInputSignal(CAB1, CTRL_KM_MAIN_POSITION, static_cast<float>(km->getMainPositionIndex()));
    initClientInputSignal(CAB1, CTRL_KM_BRAKE_SHAFT, static_cast<float>(km->getBrakeHandlePos()));
    initClientInputSignal(CAB1, CTRL_EPK_INSERTION, static_cast<float>(epk->isKey()));
    initClientInputSignal(CAB1, CTRL_KEY_EPK, static_cast<float>(epk->isKeyOn()));
    initClientInputSignal(CAB1, CTRL_LOCK_367_INSERTION, static_cast<float>(brake_lock_init_state));
    initClientInputSignal(CAB1, CTRL_BRAKE_LOCK_STATE, static_cast<float>(brake_lock_init_state));
    initClientInputSignal(CAB1, CTRL_COMBINE_KRAN, static_cast<float>(combine_crane_init_pos));
    initClientInputSignal(CAB1, CTRL_KRM_395, static_cast<float>(brake_crane->getHandlePosition()));
    initClientInputSignal(CAB1, CTRL_KVT_254, static_cast<float>(loco_crane->getHandlePosition()));
    initClientInputSignal(CAB1, CTRL_RB_BUTTON, static_cast<float>(rb_state));
    initClientInputSignal(CAB1, CTRL_RBP_BUTTON, static_cast<float>(rbp_state));
    initClientInputSignal(CAB1, CTRL_RBS_BUTTON, static_cast<float>(rbs_state));
    initClientInputSignal(CAB1, CTRL_BRAKE_FORCE_SELECTOR, static_cast<float>(brake_force_selector_pos));
    native_controls_ready = true;
}