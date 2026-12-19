#include "vl80-transformer-cooling-control.h"

void VL80TransformerCoolingControl::reset()
{
    oil_pump_switch = false;
    low_oil_bus_command = false;
    relay_247 = false;
    contactor_133 = false;
    k133_start_chain = false;
    lk_oil_interlock = false;
    contactor_129 = false;
    contactor_130 = false;
    previous_fan_start_level = false;
    switch_conflict = false;
    cold_start_required = false;
    changeover_window = false;
    pump_changeover_required = false;
    cold_start_violation = false;
    warm_low_oil_overdue = false;
    control_state_valid = true;
    oil_temperature_c = 20.0;
}

void VL80TransformerCoolingControl::step(const Inputs &in)
{
    oil_temperature_c = in.oil_temperature_c;
    oil_pump_switch = in.oil_pump_switch;
    low_oil_bus_command = in.low_oil_bus_command;
    contactor_129 = in.contactor_129;
    contactor_130 = in.contactor_130;

    // SOURCE: кнопки «Маслонасос» и «Низкая температура масла» имеют
    // механическую блокировку. Если внешний аппаратный ввод всё же выдаст
    // обе одновременно, это диагностируется. В электрической логике
    // LOW-OIL имеет безопасный приоритет: реле 247 отключает 133.
    switch_conflict =
        in.this_is_control_section &&
        in.oil_pump_switch &&
        in.local_low_oil_switch;

    // SOURCE: ведущая секция через реле 450 и провод Э34 включает реле 247
    // на всех секциях. Здесь межсекционная команда уже приходит готовой.
    relay_247 =
        in.control_power &&
        in.low_oil_bus_command;

    // SOURCE: 133 получает пуск при нажатии «Вентилятор 3» ИЛИ
    // «Вентилятор 4», при наличии соответствующего контактора 129/130,
    // кнопки МН, замкнутого РК247 и исправных ТРТ153/155.
    const bool fan_contactor_available =
        contactor_129 || contactor_130;

    const bool fan_start_level =
        in.fan3_start_pulse ||
        in.fan4_start_pulse;

    // Convert even a held external digital command into a true start edge.
    // This preserves the real self-returning button / no-auto-restart logic.
    const bool fan_start_pulse =
        fan_start_level &&
        !previous_fan_start_level;

    previous_fan_start_level = fan_start_level;

    k133_start_chain =
        in.control_power &&
        in.oil_pump_switch &&
        !relay_247 &&
        in.thermal_relays_ok &&
        fan_contactor_available;

    // Самоподхват 133. После потери цепи (247, МН OFF, ТРТ, оба 129/130 OFF)
    // контактор отпадает. После восстановления сам не включается: требуется
    // новый импульс Вентилятор 3/4 — это повторяет принцип схемы ВЛ80С.
    if (!k133_start_chain)
    {
        contactor_133 = false;
    }
    else if (!contactor_133 && fan_start_pulse)
    {
        contactor_133 = true;
    }

    // SOURCE: в цепи ЛК51–54 контакт 133 и ЗК247 работают параллельно.
    lk_oil_interlock =
        contactor_133 ||
        relay_247;

    // ------------------------------------------------------------------
    // Зимняя эксплуатация. Это ДИАГНОСТИКА, не термостатическая автоматика.
    // Operating instruction: below -15 C work starts without MN in low-oil mode;
    // after warming above -15 C the operator switches to MN. Другое эксплуатационное
    // описание указывает переходную область -15...+20 C, поэтому она также
    // экспортируется отдельно и не используется как жёсткое авто-реле.
    // ------------------------------------------------------------------
    cold_start_required =
        oil_temperature_c < coldStartThresholdC();

    changeover_window =
        oil_temperature_c >= coldStartThresholdC() &&
        oil_temperature_c <= changeoverUpperReferenceC();

    pump_changeover_required =
        oil_temperature_c > pumpChangeoverThresholdC() &&
        relay_247;

    cold_start_violation =
        cold_start_required &&
        !relay_247;

    warm_low_oil_overdue =
        oil_temperature_c > changeoverUpperReferenceC() &&
        relay_247;

    control_state_valid =
        !switch_conflict &&
        !cold_start_violation &&
        !warm_low_oil_overdue;
}
