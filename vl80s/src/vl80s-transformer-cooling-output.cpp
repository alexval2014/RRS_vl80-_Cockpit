#include "vl80s.h"

#include "vl80-fault-model.h"
#include "vl80-transformer-cooling-control.h"

#include <vl80-out-signals.h>

void VL80s::stepTransformerCoolingOutput()
{
    analogSignal[OUT_VL80_TR_CTRL_OIL_PUMP_SWITCH] =
        transformer_cooling_control->isOilPumpSwitchOn() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_LOW_OIL_BUS_COMMAND] =
        transformer_cooling_control->isLowOilBusCommandOn() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_MECH_SWITCH_CONFLICT] =
        transformer_cooling_control->isSwitchMechanicalConflict() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_RELAY_247] =
        transformer_cooling_control->isRelay247Energized() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_K133_START_CHAIN] =
        transformer_cooling_control->isContactor133StartChainAvailable() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_CONTACTOR_133] =
        transformer_cooling_control->isContactor133Closed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_K133_SELF_HOLD] =
        transformer_cooling_control->isContactor133SelfHold() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_247_NC133_OPEN] =
        transformer_cooling_control->is247NC133Open() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_247_LK_BYPASS] =
        transformer_cooling_control->is247LKBypassClosed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_PUMP_POWER_ALLOWED] =
        (transformer_cooling_control->isPumpPowerPermitted() &&
         !fault_model->isOilPumpFailed()) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_LK_OIL_INTERLOCK] =
        transformer_cooling_control->isLKOilInterlockClosed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_CONTACTOR_129] =
        transformer_cooling_control->isContactor129Closed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_CONTACTOR_130] =
        transformer_cooling_control->isContactor130Closed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_COLD_START_REQUIRED] =
        transformer_cooling_control->isColdStartRequired() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_CHANGEOVER_WINDOW] =
        transformer_cooling_control->isChangeoverWindow() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_PUMP_CHANGEOVER_REQUIRED] =
        transformer_cooling_control->isPumpChangeoverRequired() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_COLD_START_VIOLATION] =
        transformer_cooling_control->isColdStartViolation() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_WARM_LOW_OIL_OVERDUE] =
        transformer_cooling_control->isWarmLowOilModeOverdue() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_OIL_PUMP_FAULT] =
        fault_model->isOilPumpFailed() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_CTRL_STATE_VALID] =
        transformer_cooling_control->isControlStateValid() ? 1.0f : 0.0f;
}
