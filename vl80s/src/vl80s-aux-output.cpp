#include "vl80s.h"

#include "vl80-oil-pump.h"
#include "vl80-phase-splitter.h"

#include <motor-compressor-ac.h>
#include <motor-fan-ac.h>
#include <vl80-out-signals.h>

void VL80s::stepAuxOutput()
{
    analogSignal[OUT_VL80_S226_COMPRESSOR] =
        shield_226->getTumblerPos(
            Shield_226::TUMBLER_COMPRESSOR);

    analogSignal[OUT_VL80_S226_FAN2] =
        shield_226->getTumblerPos(
            Shield_226::TUMBLER_FAN2);

    analogSignal[OUT_VL80_S226_FAN4] =
        shield_226->getTumblerPos(
            Shield_226::TUMBLER_FAN4);

    analogSignal[OUT_VL80_AUX_MASTER_COMMAND] =
        (aux_cmd_valid && aux_cmd_master) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PHASE_SPLITTER_START_COMMAND] =
        (aux_cmd_valid && aux_cmd_phase_start) ? 1.0f : 0.0f;

    const bool bypass_mode =
        shield_227->getTumblerPos(
            Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER) > 0.5f;

    const bool normal_mode =
        !bypass_mode &&
        (shield_227->getTumblerPos(
            Shield_227::TUMBLER_PHASE_SPLITTER) > 0.5f);

    analogSignal[OUT_VL80_PHASE_SPLITTER_NORMAL_MODE] =
        normal_mode ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PHASE_SPLITTER_BYPASS_MODE] =
        bypass_mode ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PHASE_SPLITTER_POWERED] =
        phase_splitter->isPowered() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PHASE_SPLITTER_READY] =
        phase_splitter->isReady() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_PHASE_SPLITTER_OMEGA_RAD_S] =
        static_cast<float>(
            phase_splitter->getOmega());

    analogSignal[OUT_VL80_PHASE_SPLITTER_GENERATED_V] =
        static_cast<float>(
            phase_splitter->getGeneratedPhaseVoltage());

    analogSignal[OUT_VL80_AUX_3PH_BUS_V] =
        static_cast<float>(
            auxiliary_bus_voltage);

    for (size_t i = 0; i < motor_fans.size(); ++i)
    {
        const size_t base =
            OUT_VL80_FAN1_COMMAND + i * 4;

        analogSignal[base + 0] =
            fan_command[i] ? 1.0f : 0.0f;

        analogSignal[base + 1] =
            motor_fans[i]->isPowered() ? 1.0f : 0.0f;

        analogSignal[base + 2] =
            motor_fans[i]->isReady() ? 1.0f : 0.0f;

        analogSignal[base + 3] =
            static_cast<float>(
                motor_fans[i]->getY(0));
    }

    analogSignal[OUT_VL80_OIL_PUMP_COMMAND] =
        oil_pump_command ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_OIL_PUMP_POWERED] =
        oil_pump->isPowered() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_OIL_PUMP_READY] =
        oil_pump->isReady() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_OIL_PUMP_OMEGA_RAD_S] =
        static_cast<float>(
            oil_pump->getOmega());

    analogSignal[OUT_VL80_OIL_PUMP_FLOW_M3_H] =
        static_cast<float>(
            oil_pump->getFlowM3h());

    analogSignal[OUT_VL80_LOW_OIL_TEMP_BYPASS] =
        low_oil_temp_bypass ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_OIL_PUMP_INTERLOCK_OK] =
        oil_pump_interlock_ok ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COMPRESSOR_COMMAND] =
        compressor_command ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COMPRESSOR_POWERED] =
        motor_compressor->isPowered() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COMPRESSOR_OMEGA_RAD_S] =
        static_cast<float>(
            motor_compressor->getY(0));

    analogSignal[OUT_VL80_PRESSURE_REGULATOR_DEMAND] =
        press_reg->getState() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COOLING_TED12_READY] =
        motor_fans[0]->isReady() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COOLING_TED34_READY] =
        motor_fans[1]->isReady() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COOLING_VU61_READY] =
        motor_fans[2]->isReady() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_COOLING_VU62_READY] =
        motor_fans[3]->isReady() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TRANSFORMER_COOLING_INTERLOCK_OK] =
        transformer_cooling_interlock_ok ? 1.0f : 0.0f;

    const bool all_cooling =
        phase_splitter->isReady() ||
        (shield_227->getTumblerPos(
            Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER) > 0.5f);

    analogSignal[OUT_VL80_ALL_AUX_COOLING_READY] =
        (all_cooling &&
         motor_fans[0]->isReady() &&
         motor_fans[1]->isReady() &&
         motor_fans[2]->isReady() &&
         motor_fans[3]->isReady() &&
         oil_pump_interlock_ok)
        ? 1.0f : 0.0f;
}
