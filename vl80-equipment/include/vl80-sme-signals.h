#ifndef     VL80S_SME_SIGNALS_H
#define     VL80S_SME_SIGNALS_H

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
enum
{
    /// Количество сигналов в соединениях СМЕ
    NUM_VL80_SME_SIGNALS = 100,

    SME_OUTPUT_REF_STATE = 0,   ///< Сигнал управления соединением СМЕ
    SME_INPUT_IS_CONNECTED = 0, ///< Сигнал состояния соединения СМЕ

    SME_NUM_SECTIONS = 1,       ///< Сигнал-счётчик секций, чтобы не позволять более четырёх

    // Cигналы с ведущей секции
    SME_NO_REVERS_HANDLE = 2,   ///< Сигнал запрета реверсивки в других кабинах
    SME_NO_BRAKELOCK_KEY = 3,   ///< Сигнал запрета разблокировки УБТ в других кабинах

    // TODO // всё остальное взаимодействие секций вл80

    // Цепи управления токеоприемниками
    SME_E15_IN,
    SME_E15_OUT,

    SME_E16_IN,
    SME_E16_OUT,

    SME_E17_IN,
    SME_E17_OUT,

    SME_E35_IN,
    SME_E35_OUT,

    SME_E27_IN,
    SME_E27_OUT,

    SME_E28_IN,
    SME_E28_OUT,

    SME_E37_IN,
    SME_E37_OUT,

    SME_E30_IN,
    SME_E30_OUT,

    // Этап 6: нормализованный пакет управления тягой по СМЕ.
    SME_TRACTION_CMD_TTL,
    SME_TRACTION_MAIN_POS,
    SME_TRACTION_REVERS_POS,
    SME_TRACTION_ENABLE,
    SME_TRACTION_GV_STATE,
    SME_TRACTION_GV_RETURN,

    // Этап 6.2: команды вспомогательных машин
    SME_AUX_CMD_TTL,
    SME_AUX_MASTER,
    SME_AUX_PHASE_START,
    SME_AUX_COMPRESSOR,
    SME_AUX_FAN1,
    SME_AUX_FAN2,
    SME_AUX_FAN3,
    SME_AUX_FAN4,
    SME_AUX_LOW_OIL_TEMP,

    // Этап 6.5: реостатное торможение двух спаренных секций
    SME_BRAKE_CMD_TTL,
    SME_BRAKE_POSITION,
    SME_BRAKE_T_LEVEL,
    SME_BRAKE_FORCE_SELECTOR,
    SME_BRAKE_FIELD_CURRENT,
    SME_BRAKE_VUV_CONTROL,
    SME_BRAKE_EXCITATION_CONTACTORS,
    SME_BRAKE_LOW_SPEED_SHUNT,

    // Обратная связь ведомой секции к БУРТ ведущей
    SME_BRAKE_FEEDBACK_FORCE_N,
    SME_BRAKE_FEEDBACK_MAX_IA,
    SME_BRAKE_FEEDBACK_PROTECTION_TRIP,
    SME_RT_PAIR_PORT, // 1 = rear candidate, 0 = other/unknown
    SME_RT_PAIR_ACK,  // accepted command, not actual braking
    SME_RT_SESSION,
    SME_RT_ACK_SESSION,

};

#endif // VL80S_SME_SIGNALS_H
