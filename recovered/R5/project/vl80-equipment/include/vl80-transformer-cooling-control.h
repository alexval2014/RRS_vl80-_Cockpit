#ifndef VL80_TRANSFORMER_COOLING_CONTROL_H
#define VL80_TRANSFORMER_COOLING_CONTROL_H

/// Дискретная схема управления охлаждением тягового трансформатора ВЛ80С.
///
/// Этап 6.9C моделирует именно электрическую логику управления:
/// - контактор 133 маслонасоса;
/// - реле 247 режима «Низкая температура масла»;
/// - механическую взаимоисключающую связь кнопок МН / низкой температуры;
/// - самоподхват 133 после пуска через Вентилятор 3 или Вентилятор 4;
/// - блок-контакт 133 и шунтирующий его ЗК247 в цепи ЛК51–54;
/// - эксплуатационные зимние состояния по температуре масла.
///
/// Температура НЕ переключает аппараты автоматически. Реальный алгоритм
/// ручной: машинист выбирает режим кнопками. Температура формирует только
/// диагностические признаки правильности режима.
class VL80TransformerCoolingControl
{
public:
    struct Inputs
    {
        bool control_power = false;

        /// Локальная кнопка «Маслонасос» щитка 227 данной секции.
        bool oil_pump_switch = false;

        /// Команда «Низкая температура масла», распространённая с ведущей
        /// секции по межсекционной цепи (аналог цепи через 450 -> Э34 -> 247).
        bool low_oil_bus_command = false;

        /// Для диагностики невозможной в реальном механизме комбинации.
        bool local_low_oil_switch = false;
        bool this_is_control_section = false;

        /// Состояние контакторов МВ3 / МВ4 (129 / 130).
        bool contactor_129 = false;
        bool contactor_130 = false;

        /// Импульсы кнопок «Вентилятор 3/4» — пусковая ветвь 133.
        bool fan3_start_pulse = false;
        bool fan4_start_pulse = false;

        /// ТРТ153/155. Пока внешний вход, т.к. токовая тепловая модель
        /// двигателя 4ТТ ещё не реализована. В 6.9C подаётся true.
        bool thermal_relays_ok = true;

        /// Температура масла в баке из 6.9B.
        double oil_temperature_c = 20.0;
    };

    void reset();
    void step(const Inputs &in);

    bool isOilPumpSwitchOn() const { return oil_pump_switch; }
    bool isLowOilBusCommandOn() const { return low_oil_bus_command; }
    bool isRelay247Energized() const { return relay_247; }
    bool isContactor133Closed() const { return contactor_133; }
    bool isContactor133StartChainAvailable() const { return k133_start_chain; }
    bool isContactor133SelfHold() const { return contactor_133; }

    bool is247NC133Open() const { return relay_247; }
    bool is247LKBypassClosed() const { return relay_247; }
    bool isLKOilInterlockClosed() const { return lk_oil_interlock; }
    bool isPumpPowerPermitted() const { return contactor_133; }

    bool isSwitchMechanicalConflict() const { return switch_conflict; }
    bool isColdStartRequired() const { return cold_start_required; }
    bool isChangeoverWindow() const { return changeover_window; }
    bool isPumpChangeoverRequired() const { return pump_changeover_required; }
    bool isColdStartViolation() const { return cold_start_violation; }
    bool isWarmLowOilModeOverdue() const { return warm_low_oil_overdue; }
    bool isControlStateValid() const { return control_state_valid; }

    bool isContactor129Closed() const { return contactor_129; }
    bool isContactor130Closed() const { return contactor_130; }

    double getOilTemperatureC() const { return oil_temperature_c; }

    static constexpr double coldStartThresholdC() { return -15.0; }
    static constexpr double pumpChangeoverThresholdC() { return -15.0; }
    static constexpr double changeoverUpperReferenceC() { return 20.0; }

private:
    bool oil_pump_switch = false;
    bool low_oil_bus_command = false;
    bool relay_247 = false;
    bool contactor_133 = false;
    bool k133_start_chain = false;
    bool lk_oil_interlock = false;

    bool contactor_129 = false;
    bool contactor_130 = false;
    bool previous_fan_start_level = false;

    bool switch_conflict = false;
    bool cold_start_required = false;
    bool changeover_window = false;
    bool pump_changeover_required = false;
    bool cold_start_violation = false;
    bool warm_low_oil_overdue = false;
    bool control_state_valid = true;

    double oil_temperature_c = 20.0;
};

#endif // VL80_TRANSFORMER_COOLING_CONTROL_H
