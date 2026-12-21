#ifndef VL80_CONTROLS_H
#define VL80_CONTROLS_H

#include <cstdint>

/**
 * Stage 6.15M — VL80S control contract for native RRS 1.10 control_inputs.
 *
 * Baseline:
 *   RRS v1.10.0-devel @ 12bcc7490eab0010a8eb8355dcb4a839cf3b167b
 *   public maisvendoo/vl80 master @ e7caceaad14749b631adef98ab3a35aed5278c72
 *
 * Policy:
 * - IDs 100..167 intentionally follow the current VL60 RRS 1.10 map where the
 *   physical function is equivalent. This simplifies common hardware clients.
 * - ID 168 starts the VL80-specific extension block.
 * - These are ControlID values. They are NOT analogSignal/Feedback SignalIDs.
 * - Network StructureType numeric values are deliberately not defined here.
 */
enum VL80ControlID : std::uint16_t
{
    CTRL_TUMBLER_PNT = 100,  ///< Токоприёмники; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_PNT1 = 101,  ///< Токоприёмник 1/передний; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_PNT2 = 102,  ///< Токоприёмник 2/задний; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_MAIN_SWITCH_ON = 103,  ///< Главный выключатель; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_RETURN_PROTECTION = 104,  ///< Возврат защиты ГВ; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_FR = 105,  ///< Фазорасщепитель; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_MK = 106,  ///< Мотор-компрессор; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_MV1 = 107,  ///< Мотор-вентилятор 1; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_MV2 = 108,  ///< Мотор-вентилятор 2; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_MV3 = 109,  ///< Мотор-вентилятор 3; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_MV4 = 110,  ///< Мотор-вентилятор 4; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_RESERVED_COMMON_MV5 = 111,  ///< Резерв совместимости: МВ5; Reserved; -; RESERVED
    CTRL_RESERVED_COMMON_MV6 = 112,  ///< Резерв совместимости: МВ6; Reserved; -; RESERVED
    CTRL_TUMBLER_CU = 113,  ///< Цепи управления; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_SPOT_HIGH = 114,  ///< Прожектор яркий; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_SPOT_LOW = 115,  ///< Прожектор тусклый; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_CAB_LIGHT_LOW = 116,  ///< Освещение кабины тусклое; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_CAB_LIGHT_HIGH = 117,  ///< Освещение кабины яркое; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_LIGHT_DEVICES = 118,  ///< Освещение приборов; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_BUF_LIGHT_L = 119,  ///< Буферный фонарь левый; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_BUF_LIGHT_R = 120,  ///< Буферный фонарь правый; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_BUF_COLOR_L = 121,  ///< Цвет буферного фонаря левый; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_BUF_COLOR_R = 122,  ///< Цвет буферного фонаря правый; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_TUMBLER_EPB = 123,  ///< ЭПТ; Toggle; 0/1; COMMON_RESERVED_FOR_VL80_VERIFY
    CTRL_REVERS_INSERTION = 124,  ///< Вставка/извлечение реверсивной рукоятки; Toggle; 0/1; PUBLIC_VL80_KM84
    CTRL_EPK_INSERTION = 125,  ///< Вставка/извлечение ЭПК; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_LOCK_367_INSERTION = 126,  ///< Блокировка 367; Toggle; 0/1; PUBLIC_VL80_BRAKE_LOCK
    CTRL_KEY_EPK = 127,  ///< Ключ ЭПК; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_REVERS_POSITION = 128,  ///< Реверсивный вал КМ-84; Switcher; 0..5; PUBLIC_VL80_KM84
    CTRL_KM_MAIN_POSITION = 129,  ///< Главный вал КМ-84; Switcher; 0..7; PUBLIC_VL80_KM84
    CTRL_KRM_395 = 130,  ///< Поездной кран 395; Switcher; 0..6; PUBLIC_VL80_BRAKES
    CTRL_KVT_254 = 131,  ///< Кран 254; Axis; -0.03..1; PUBLIC_VL80_BRAKES
    CTRL_COMBINE_KRAN = 132,  ///< Комбинированный кран; Switcher; -1..1; PUBLIC_VL80_BRAKES
    CTRL_SAND_BUTTON = 133,  ///< Песок; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_WHISTLE_BUTTON = 134,  ///< Свисток; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_TIFON_BUTTON = 135,  ///< Тифон; Button; 0/1; COMMON_VL60_COMPAT
    CTRL_RBS_BUTTON = 136,  ///< РБС; Button; 0/1; PUBLIC_VL80_SIGNALS
    CTRL_RB_BUTTON = 137,  ///< РБ; Button; 0/1; PUBLIC_VL80_SIGNALS
    CTRL_RBP_BUTTON = 138,  ///< РБ помощника; Button; 0/1; PUBLIC_VL80_SIGNALS
    CTRL_AUTOPILOT = 139,  ///< Автоведение; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_SHUNTING_MODE = 140,  ///< Маневровый режим; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_ANGLECOCK_BP_FWD = 141,  ///< Концевой кран ТМ вперёд; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_ANGLECOCK_BP_BWD = 142,  ///< Концевой кран ТМ назад; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_ANGLECOCK_FL_FWD = 143,  ///< Концевой кран ПМ вперёд; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_ANGLECOCK_FL_BWD = 144,  ///< Концевой кран ПМ назад; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_ANGLECOCK_BC_FWD = 145,  ///< Концевой кран ТЦ вперёд; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_ANGLECOCK_BC_BWD = 146,  ///< Концевой кран ТЦ назад; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_AUTOSTART_PROGRAM = 147,  ///< Автозапуск; Button; 0/1; COMMON_OPTIONAL
    CTRL_AUTOSTOP_PROGRAM = 148,  ///< Автоостанов; Button; 0/1; COMMON_OPTIONAL
    CTRL_HOSE_BP_FWD = 149,  ///< Рукав ТМ вперёд; Switcher; 0..2; COMMON_VL60_COMPAT
    CTRL_HOSE_BP_BWD = 150,  ///< Рукав ТМ назад; Switcher; 0..2; COMMON_VL60_COMPAT
    CTRL_HOSE_FL_FWD = 151,  ///< Рукав ПМ вперёд; Switcher; 0..2; COMMON_VL60_COMPAT
    CTRL_HOSE_FL_BWD = 152,  ///< Рукав ПМ назад; Switcher; 0..2; COMMON_VL60_COMPAT
    CTRL_HOSE_BC_FWD = 153,  ///< Рукав ТЦ вперёд; Switcher; 0..2; COMMON_VL60_COMPAT
    CTRL_HOSE_BC_BWD = 154,  ///< Рукав ТЦ назад; Switcher; 0..2; COMMON_VL60_COMPAT
    CTRL_TUMBLER_RADIO = 155,  ///< Радиостанция; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_AUTOSAND = 156,  ///< Автоматическая подача песка; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_P_TIFON = 157,  ///< Тифон на пульте; Button; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_P_WHISTLE = 158,  ///< Свисток на пульте; Button; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_P_CAB_HEAT = 159,  ///< Обогрев кабины; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_P_SHASSIS_LIGHT = 160,  ///< Освещение ходовой части; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_P_ALSN_CHECK = 161,  ///< Проверка АЛСН; Toggle; 0/1; COMMON_OPTIONAL
    CTRL_TUMBLER_P_RESERVE1 = 162,  ///< Резервный тумблер 1; Toggle; 0/1; RESERVED
    CTRL_TUMBLER_P_RESERVE2 = 163,  ///< Резервный тумблер 2; Toggle; 0/1; RESERVED
    CTRL_OPER_ROD_FWD = 164,  ///< Расцепной рычаг передний; Switcher; 0..2 (0 сброс, 1 нейтраль, 2 расцепить); COMMON_VL60_COMPAT
    CTRL_OPER_ROD_BWD = 165,  ///< Расцепной рычаг задний; Switcher; 0..2 (0 сброс, 1 нейтраль, 2 расцепить); COMMON_VL60_COMPAT
    CTRL_OPER_ROD_FIX_FWD = 166,  ///< Фиксация расцепного рычага переднего; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_OPER_ROD_FIX_BWD = 167,  ///< Фиксация расцепного рычага заднего; Toggle; 0/1; COMMON_VL60_COMPAT
    CTRL_KM_BRAKE_SHAFT = 168,  ///< Тормозной вал КМ-84; Axis; 0.0..1.0; VL80_SPECIFIC
    CTRL_TUMBLER_AUX_MACHINES = 169,  ///< Вспомогательные машины; Toggle; 0/1; VL80_SPECIFIC
    CTRL_TUMBLER_CAB_HEAT_3 = 170,     ///< Обогрев кабины: группа 3 печи; Toggle; 0/1; VL80_SPECIFIC
    CTRL_TUMBLER_DOCS_LIGHT1 = 171,    ///< Освещение документов 1; Toggle; 0/1; VL80_SPECIFIC
    CTRL_TUMBLER_DOCS_LIGHT2 = 172,    ///< Освещение документов 2; Toggle; 0/1; VL80_SPECIFIC
    CTRL_TUMBLER_GREEN_LIGHT = 173,    ///< Зеленое служебное освещение; Toggle; 0/1; VL80_SPECIFIC
    CTRL_TUMBLER_LOCO_SIGNALING = 174, ///< Локомотивная сигнализация; Toggle; 0/1; VL80_SPECIFIC
    CTRL_SIGNAL_LIGHTS = 175, // Сохранённый орган поздней физической ветки
    CTRL_AUX_COMPRESSOR = 176, // Сохранённый орган поздней физической ветки
    CTRL_BRAKE_LOCK_STATE = 177, // Сохранённый орган поздней физической ветки
    CTRL_S226_COMPRESSOR = 178, // Сохранённый орган поздней физической ветки
    CTRL_S226_FAN2 = 179, // Сохранённый орган поздней физической ветки
    CTRL_S226_FAN4 = 180, // Сохранённый орган поздней физической ветки
    CTRL_S227_WITHOUT_PHASE_SPLITTER = 181, // Сохранённый орган поздней физической ветки
    CTRL_S227_PHASE_SPLITTER = 182, // Сохранённый орган поздней физической ветки
    CTRL_S227_FAN1 = 183, // Сохранённый орган поздней физической ветки
    CTRL_S227_FAN3 = 184, // Сохранённый орган поздней физической ветки
    CTRL_S227_OILPUMP = 185, // Сохранённый орган поздней физической ветки
    CTRL_S227_LOW_OIL_TEMPERATURE = 186, // Сохранённый орган поздней физической ветки
    CTRL_BRAKE_FORCE_SELECTOR = 187, // Сохранённый орган поздней физической ветки
    CTRL_ANGLECOCK_IL_BWD = 188, ///< Концевой кран ИМ назад; Toggle; 0/1; COMMON (VL80_SPECIFIC)
    CTRL_HOSE_IL_BWD = 189, ///< Рукав ИМ назад; Switcher; 0..2; COMMON (VL80_SPECIFIC)
    CTRL_SHUTOFF_PANT = 190, ///< Разобщительный кран токоприёмников; Toggle; 0/1; COMMON
    CTRL_SHUTOFF_AD_PAIR = 191, ///< КН8/КН20 вместе; Toggle; 0/1; COMMON
    CTRL_SME_FWD = 192, ///< Передний соединитель СМЕ; Switcher; 0..2; COMMON
    CTRL_SME_BWD = 193, ///< Задний соединитель СМЕ; Switcher; 0..2; COMMON
};

static constexpr std::uint16_t VL80_CTRL_COMMON_FIRST = 100;
static constexpr std::uint16_t VL80_CTRL_COMMON_LAST  = 167;
static constexpr std::uint16_t VL80_CTRL_SPEC_FIRST   = 168;
static constexpr std::uint16_t VL80_CTRL_SPEC_LAST    = 199;

#endif // VL80_CONTROLS_H