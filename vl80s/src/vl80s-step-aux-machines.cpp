#include <vl80-trac-transformer.h>
#include "vl80s.h"

#include "vl80-oil-pump.h"
#include "vl80-transformer-cooling-control.h"
#include "vl80-thermal-relay-trt.h"
#include "vl80-fault-model.h"
#include "vl80-phase-splitter.h"

#include <motor-fan-ac.h>

#include <algorithm>
#include <cmath>


namespace
{
// SOURCE: AE92-402, 380 V / 90 A. Apparent input at nominal current.
constexpr double VL80S_AE92_NOMINAL_VA =
    1.7320508075688772 * 380.0 * 90.0;

// MODEL/CALIBRATION: fans/compressor are not permanently at nameplate load.
// 0.70 keeps five main AE92 drives near the documented 225 kVA
// own-needs envelope under a representative running condition.
constexpr double VL80S_AE92_CONNECTED_LOAD_FACTOR = 0.70;

// SOURCE: 4TT-63/10, 380 V / 7.5 A (three-phase nominal current).
constexpr double VL80S_OIL_PUMP_INPUT_VA =
    1.7320508075688772 * 380.0 * 7.5;

// MODEL/CALIBRATION: small overhead for the phase converter itself.
constexpr double VL80S_PHASE_SPLITTER_OVERHEAD_FACTOR = 1.04;
}

void VL80s::stepAuxMachines(const double &t,
                            const double &dt)
{
    const double own_needs_voltage =
        traction_transformer->getOwnNeedsVoltage();

    // Местный щиток 227 выбирает:
    // - нормальную работу через ФР;
    // - аварийную работу "Без ФР".
    const bool bypass_mode =
        shield_227->getTumblerPos(
            Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER) > 0.5f;

    const bool normal_mode =
        !bypass_mode &&
        (shield_227->getTumblerPos(
            Shield_227::TUMBLER_PHASE_SPLITTER) > 0.5f);

    phase_splitter->setSupplyVoltage(
        fault_model->isPhaseSplitterFailed()
        ? 0.0
        : own_needs_voltage);

    phase_splitter->setAuxMachinesEnabled(
        aux_cmd_valid && aux_cmd_master);

    phase_splitter->setNormalMode(
        normal_mode);

    phase_splitter->setStartCommand(
        aux_cmd_valid && aux_cmd_phase_start);

    phase_splitter->step(t, dt);

    // Эффективное напряжение трёхфазной сети вспомогательных машин.
    //
    // Нормальный режим: ограничиваемся слабейшей из двигательной
    // и генераторной фаз.
    //
    // "Без ФР": функциональная модель аварийной конденсаторной схемы.
    // Детальную несимметрию фаз оставляем будущему электрическому подэтапу.
    auxiliary_bus_voltage = 0.0;

    if (aux_cmd_valid && aux_cmd_master)
    {
        if (normal_mode && phase_splitter->isReady())
        {
            auxiliary_bus_voltage =
                std::min(
                    own_needs_voltage,
                    phase_splitter->getGeneratedPhaseVoltage());
        }
        else if (bypass_mode)
        {
            auxiliary_bus_voltage =
                own_needs_voltage;
        }
    }

    // Местные щитки параллельной работы:
    // 227 -> МВ1, МВ3, МН
    // 226 -> МВ2, МВ4, МК
    //
    // Кнопки МВ1..МВ4 на щитке 224 — без фиксации. Поэтому
    // здесь моделируем самоподхват пусковых контакторов: короткий
    // импульс START оставляет соответствующий вентилятор включённым
    // до снятия «Вспомогательные машины» либо местного разрешения.
    const std::array<bool, NUM_MOTOR_FANS> local_fan_enable =
    {
        shield_227->getTumblerPos(Shield_227::TUMBLER_FAN1) > 0.5f,
        shield_226->getTumblerPos(Shield_226::TUMBLER_FAN2) > 0.5f,
        shield_227->getTumblerPos(Shield_227::TUMBLER_FAN3) > 0.5f,
        shield_226->getTumblerPos(Shield_226::TUMBLER_FAN4) > 0.5f
    };

    const std::array<bool, NUM_MOTOR_FANS> start_pulse =
    {
        aux_cmd_fan1,
        aux_cmd_fan2,
        aux_cmd_fan3,
        aux_cmd_fan4
    };

    if (!aux_cmd_valid || !aux_cmd_master)
    {
        fan_run_latch.fill(false);
    }
    else
    {
        for (size_t i = 0; i < fan_run_latch.size(); ++i)
        {
            if (!local_fan_enable[i])
                fan_run_latch[i] = false;
            else if (start_pulse[i])
                fan_run_latch[i] = true;
        }
    }

    for (size_t i = 0; i < motor_fans.size(); ++i)
    {
        fan_command[i] =
            aux_cmd_valid &&
            aux_cmd_master &&
            local_fan_enable[i] &&
            fan_run_latch[i];

        motor_fans[i]->setPowerVoltage(
            (fan_command[i] &&
             !fault_model->isFanFailed(i))
            ? auxiliary_bus_voltage
            : 0.0);

        motor_fans[i]->step(t, dt);
    }

    // ----------------------------------------------------------
    // Stage 6.9C: реальная дискретная схема 129/130 -> 133 и 247.
    // SOURCE:
    // - 133 запускается от импульса Вентилятор 3 ИЛИ Вентилятор 4;
    // - 133 становится на самоподхват;
    // - РК247 запрещает катушку 133;
    // - ЗК247 шунтирует 3K133 в цепи ЛК51-54;
    // - low-oil command comes from leading section through SME/E34 analogue.
    // ----------------------------------------------------------
    VL80TransformerCoolingControl::Inputs tr_cooling_in;
    tr_cooling_in.control_power =
        aux_cmd_valid && aux_cmd_master;

    tr_cooling_in.oil_pump_switch =
        shield_227->getTumblerPos(
            Shield_227::TUMBLER_OILPUMP) > 0.5f;

    tr_cooling_in.low_oil_bus_command =
        aux_cmd_low_oil_temp;

    tr_cooling_in.local_low_oil_switch =
        shield_227->getTumblerPos(
            Shield_227::TUMBLER_LOW_OIL_TEMPERATURE) > 0.5f;

    tr_cooling_in.this_is_control_section =
        km->isReversHandle();

    tr_cooling_in.contactor_129 =
        fan_command[FAN3_IDX];
    tr_cooling_in.contactor_130 =
        fan_command[FAN4_IDX];

    tr_cooling_in.fan3_start_pulse =
        aux_cmd_fan3;
    tr_cooling_in.fan4_start_pulse =
        aux_cmd_fan4;

    // Stage 6.9D: actual normally-closed contacts of TRT-121 №153/155.
    // A tripped relay opens the K133 coil chain. After self-return K133 still
    // does not restart until a fresh FAN3/FAN4 start edge arrives (6.9C).
    tr_cooling_in.thermal_relays_ok =
        trt153->isContactClosed() &&
        trt155->isContactClosed();

    tr_cooling_in.oil_temperature_c =
        traction_transformer->getOilBulkTemperatureC();

    transformer_cooling_control->step(
        tr_cooling_in);

    // Compatibility mirrors used by stages 6.2..6.9B.
    low_oil_temp_bypass =
        transformer_cooling_control->isRelay247Energized();

    oil_pump_command =
        transformer_cooling_control->isContactor133Closed();

    // Physical 4TT-63/10 model needs the actual transformer-oil temperature.
    oil_pump->setOilTemperatureC(
        traction_transformer->getOilBulkTemperatureC());

    oil_pump->setPowerVoltage(
        (transformer_cooling_control->isPumpPowerPermitted() &&
         !fault_model->isOilPumpFailed())
        ? auxiliary_bus_voltage
        : 0.0);

    oil_pump->step(t, dt);

    // Close the thermal-energy loop: heat leaving the 4TT motor winding
    // enters the ODCE bulk-oil node on the transformer thermal step.
    traction_transformer->setOilPumpMotorHeatW(
        oil_pump->getMotorToOilHeatW());

    // TRT153/155 are panel-mounted thermal relays. Their thermal setting is
    // corrected by equipment ambient temperature, not by oil temperature.
    const double trt_ambient_c =
        traction_transformer->getAmbientTemperatureC();

    trt153->step(oil_pump->getCurrentA(), trt_ambient_c, dt);
    trt155->step(oil_pump->getCurrentA(), trt_ambient_c, dt);

    oil_pump_interlock_ok =
        transformer_cooling_control->isLKOilInterlockClosed();

    // Transformer radiator path is physically MВ3/MВ4, not MВ1.
    transformer_cooling_interlock_ok =
        motor_fans[FAN3_IDX]->isReady() &&
        motor_fans[FAN4_IDX]->isReady() &&
        (oil_pump->isReady() || low_oil_temp_bypass);


    // ----------------------------------------------------------
    // Этап 6.9A: агрегированная электрическая нагрузка ОСН.
    //
    // В базовых классах RRS ACMotorFan/ACMotorCompressor пока нет
    // электрического тока, поэтому здесь не подменяем физику выдуманным
    // per-motor I(t). Считаем только эквивалентную нагрузку шины,
    // документируя калибровочные коэффициенты.
    //
    // Значение используется трансформатором на следующем simulation step;
    // это осознанная однокадровая обратная связь, устойчивая для algebraic
    // electrical equivalent stage 6.9A.
    // ----------------------------------------------------------
    size_t active_ae92_count = 0;

    for (size_t i = 0; i < motor_fans.size(); ++i)
    {
        if (motor_fans[i]->isPowered())
            ++active_ae92_count;
    }

    // Мотор-компрессор также относится к основным 380-V нагрузкам.
    // Его AC class does not expose current, so command + live 3-phase bus
    // is used as the aggregate-load condition.
    if (compressor_command && auxiliary_bus_voltage > 300.0)
        ++active_ae92_count;

    double own_needs_apparent_va =
        static_cast<double>(active_ae92_count) *
        VL80S_AE92_NOMINAL_VA *
        VL80S_AE92_CONNECTED_LOAD_FACTOR;

    if (oil_pump->isPowered())
        own_needs_apparent_va += VL80S_OIL_PUMP_INPUT_VA;

    if (normal_mode && phase_splitter->isPowered())
        own_needs_apparent_va *= VL80S_PHASE_SPLITTER_OVERHEAD_FACTOR;

    const double own_needs_current_estimate =
        (own_needs_voltage > 100.0)
        ? own_needs_apparent_va / own_needs_voltage
        : 0.0;

    traction_transformer->setOwnNeedsLoadCurrent(
        std::clamp(
            own_needs_current_estimate,
            0.0,
            1000.0));
}
