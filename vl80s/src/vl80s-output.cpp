#include "vl80s.h"
#include <vl80-out-signals.h>
#include <pneumo-brake-lock.h>

#include <cmath>

void VL80s::stepNormalizedOutput()
{
    analogSignal[OUT_VL80_SPEED_MPS_SIGNED] = static_cast<float>(velocity);
    analogSignal[OUT_VL80_SPEED_KMH] = static_cast<float>(std::abs(velocity) * Physics::kmh);

    analogSignal[OUT_VL80_PRESSURE_FL_MPA] = static_cast<float>(main_reservoir->getPressure());
    analogSignal[OUT_VL80_PRESSURE_BP_MPA] = static_cast<float>(brakepipe->getPressure());
    analogSignal[OUT_VL80_PRESSURE_ER_MPA] = static_cast<float>(brake_crane->getERpressure());
    analogSignal[OUT_VL80_PRESSURE_BC_FWD_MPA] = static_cast<float>(brake_mech[TROLLEY_FWD]->getBCpressure());
    analogSignal[OUT_VL80_PRESSURE_BC_BWD_MPA] = static_cast<float>(brake_mech[TROLLEY_BWD]->getBCpressure());
    analogSignal[OUT_VL80_PRESSURE_SUPPLY_MPA] = static_cast<float>(supply_reservoir->getPressure());
    analogSignal[OUT_VL80_PRESSURE_IMPULSE_MPA] = static_cast<float>(impulse_line->getPressure());
    analogSignal[OUT_VL80_PRESSURE_PANT_RES_MPA] = static_cast<float>(pant_reservoir->getPressure());
    analogSignal[OUT_VL80_PRESSURE_GV_RES_MPA] = static_cast<float>(switch_reservoir->getPressure());
    analogSignal[OUT_VL80_PRESSURE_BC_LINE_MPA] = static_cast<float>(bc_line->getInputPressure());

    analogSignal[OUT_VL80_KM_REVERS_HANDLE_INSERTED] = km->isReversHandle() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_KM_REVERS_POSITION] = static_cast<float>(km->getReversPositionIndex());
    analogSignal[OUT_VL80_KM_MAIN_POSITION] = static_cast<float>(km->getMainPositionIndex());
    analogSignal[OUT_VL80_KM_BRAKE_POSITION] = static_cast<float>(km->getBrakePositionIndex());
    analogSignal[OUT_VL80_KM_BRAKE_T_LEVEL] = static_cast<float>(km->getBrakeTLevel());
    analogSignal[OUT_VL80_KM_BRAKE_SHAFT_ANGLE_DEG] = static_cast<float>(km->getBrakeShaftAngle());

    analogSignal[OUT_VL80_BRAKE_LOCK_HANDLE_INSERTED] = brake_lock->isLockHandle() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_BRAKE_LOCK_STATE_ON] = brake_lock->isStateOn() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_COMBINE_CRANE_POSITION] = static_cast<float>(brake_lock->getCombineCraneHandlePosition());
    analogSignal[OUT_VL80_KRM395_POSITION] = static_cast<float>(brake_crane->getHandlePosition());
    analogSignal[OUT_VL80_KVT254_POSITION] = static_cast<float>(loco_crane->getHandlePosition());
    analogSignal[OUT_VL80_KVT254_HANDLE_SHIFT] = static_cast<float>(loco_crane->getHandleShift());

    analogSignal[OUT_VL80_S223_PANTS] = shield_223->getTumblerPos(Shield_223::TUMBLER_PANTS);
    analogSignal[OUT_VL80_S223_PANT_FWD] = shield_223->getTumblerPos(Shield_223::TUMBLER_PANT_FWD);
    analogSignal[OUT_VL80_S223_PANT_BWD] = shield_223->getTumblerPos(Shield_223::TUMBLER_PANT_BWD);
    analogSignal[OUT_VL80_S223_GV_OFF] = shield_223->getTumblerPos(Shield_223::TUMBLER_GV_OFF);
    analogSignal[OUT_VL80_S223_GV_ON_RETURN] = shield_223->getTumblerPos(Shield_223::TUMBLER_GV_ON);
    analogSignal[OUT_VL80_S223_CONTROL_CIRCUIT] = shield_223->getTumblerPos(Shield_223::TUMBLER_CTRL_CIRCUIT);
    analogSignal[OUT_VL80_S223_SPOTLIGHT_LOW] = shield_223->getTumblerPos(Shield_223::TUMBLER_SPOT_LIGHT);
    analogSignal[OUT_VL80_S223_SPOTLIGHT_HIGH] = shield_223->getTumblerPos(Shield_223::TUMBLER_SPOT_LIGHT_BRIGHT);

    analogSignal[OUT_VL80_S224_AUX_MACHINES] = shield_224->getTumblerPos(Shield_224::TUMBLER_AUX_MASHINES);
    analogSignal[OUT_VL80_S224_PHASE_SPLITTER] = shield_224->getTumblerPos(Shield_224::TUMBLER_PHASE_SPLITTER);
    analogSignal[OUT_VL80_S224_COMPRESSORS] = shield_224->getTumblerPos(Shield_224::TUMBLER_COMPRESSORS);
    analogSignal[OUT_VL80_S224_FAN1] = shield_224->getTumblerPos(Shield_224::TUMBLER_FAN1);
    analogSignal[OUT_VL80_S224_FAN2] = shield_224->getTumblerPos(Shield_224::TUMBLER_FAN2);
    analogSignal[OUT_VL80_S224_FAN3] = shield_224->getTumblerPos(Shield_224::TUMBLER_FAN3);
    analogSignal[OUT_VL80_S224_FAN4] = shield_224->getTumblerPos(Shield_224::TUMBLER_FAN4);
    analogSignal[OUT_VL80_S224_SIGNAL_LIGHTS] = shield_224->getTumblerPos(Shield_224::TUMBLER_SIGNAL_LIGHTS);
    analogSignal[OUT_VL80_S224_AUTOSAND] = shield_224->getTumblerPos(Shield_224::TUMBLER_SAND_AUTO);

    analogSignal[OUT_VL80_S225_LOCO_SIGNALING] = shield_225->getTumblerPos(Shield_225::TUMBLER_LOCO_SIGNALING);
    analogSignal[OUT_VL80_S225_ALSN_CHECK] = shield_225->getTumblerPos(Shield_225::TUMBLER_CHECK_ALSN);
    analogSignal[OUT_VL80_S225_TAILLIGHT_RIGHT] = shield_225->getTumblerPos(Shield_225::TUMBLER_TAILLIGHT_RIGHT);
    analogSignal[OUT_VL80_S225_TAILLIGHT_LEFT] = shield_225->getTumblerPos(Shield_225::TUMBLER_TAILLIGHT_LEFT);
    analogSignal[OUT_VL80_S225_GAUGES_LIGHT] = shield_225->getTumblerPos(Shield_225::TUMBLER_GAUGES_LIGHT);
    analogSignal[OUT_VL80_S225_BOGIE_LIGHT] = shield_225->getTumblerPos(Shield_225::TUMBLER_BOGIE_LIGHT);
    analogSignal[OUT_VL80_S225_CAB_LIGHT_HIGH] = shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_LIGHT_HIGH);
    analogSignal[OUT_VL80_S225_CAB_LIGHT_LOW] = shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_LIGHT_LOW);
    analogSignal[OUT_VL80_S225_CAB_HEAT_2] = shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_HEAT_2);
    analogSignal[OUT_VL80_S225_CAB_HEAT_3] = shield_225->getTumblerPos(Shield_225::TUMBLER_CAB_HEAT_3);
    analogSignal[OUT_VL80_S225_WHISTLE] = shield_225->getTumblerPos(Shield_225::TUMBLER_SVISTOK);
    analogSignal[OUT_VL80_S225_TIFON] = shield_225->getTumblerPos(Shield_225::TUMBLER_TIFON);
    analogSignal[OUT_VL80_S225_DOCS_LIGHT1] = shield_225->getTumblerPos(Shield_225::TUMBLER_DOCS_LIGHT1);
    analogSignal[OUT_VL80_S225_DOCS_LIGHT2] = shield_225->getTumblerPos(Shield_225::TUMBLER_DOCS_LIGHT2);
    analogSignal[OUT_VL80_S225_GREEN_LIGHT] = shield_225->getTumblerPos(Shield_225::TUMBLER_GREEN_LIGHT);

    analogSignal[OUT_VL80_S227_WITHOUT_PHASE_SPLITTER] = shield_227->getTumblerPos(Shield_227::TUMBLER_WITHOUT_PHASE_SPLITTER);
    analogSignal[OUT_VL80_S227_PHASE_SPLITTER] = shield_227->getTumblerPos(Shield_227::TUMBLER_PHASE_SPLITTER);
    analogSignal[OUT_VL80_S227_FAN1] = shield_227->getTumblerPos(Shield_227::TUMBLER_FAN1);
    analogSignal[OUT_VL80_S227_FAN3] = shield_227->getTumblerPos(Shield_227::TUMBLER_FAN3);
    analogSignal[OUT_VL80_S227_OILPUMP] = shield_227->getTumblerPos(Shield_227::TUMBLER_OILPUMP);
    analogSignal[OUT_VL80_S227_LOW_OIL_TEMPERATURE] = shield_227->getTumblerPos(Shield_227::TUMBLER_LOW_OIL_TEMPERATURE);
    analogSignal[OUT_VL80_S227_AUX_COMPRESSOR] = shield_227->getTumblerPos(Shield_227::TUMBLER_AUX_COMPRESSOR);

    analogSignal[OUT_VL80_PANT_RELATIVE_HEIGHT] = static_cast<float>(pantograph->getRelativeHeight());
    analogSignal[OUT_VL80_PANT_HEIGHT_M] = static_cast<float>(pantograph->getHeight());
    analogSignal[OUT_VL80_PANT_CONTACT] = pantograph->isContact() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_PANT_LINE_VOLTAGE_V] = static_cast<float>(pantograph->getVoltage());
    analogSignal[OUT_VL80_PANT_LINE_FREQUENCY_HZ] = static_cast<float>(pantograph->getFrequency());
    analogSignal[OUT_VL80_PANT_DRIVE_PRESSURE_MPA] = static_cast<float>(pantograph->getPneumodrivePressure());

    stepSafetyOutput();

    stepTractionOutput();

    stepAuxOutput();

    stepProtectionOutput();

    stepEKGCommutationOutput();

    stepRheostaticBrakeOutput();

    stepBrakeInteractionOutput();

    stepThermalOutput();

    stepFaultOutput();
    stepTransformerElectricalOutput();
    stepTransformerCoolingOutput();
    stepOilPumpProtectionOutput();
    stepNB418K6Output();
    stepNB418K6ThermalOutput();
}
