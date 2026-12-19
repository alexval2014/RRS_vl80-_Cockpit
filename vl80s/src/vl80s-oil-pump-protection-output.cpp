#include "vl80s.h"

#include "vl80-oil-pump.h"
#include "vl80-thermal-relay-trt.h"

#include <vl80-out-signals.h>

#include <algorithm>

void VL80s::stepOilPumpProtectionOutput()
{
    analogSignal[OUT_VL80_4TT_VOLTAGE_V] =
        static_cast<float>(oil_pump->getPowerVoltage());

    analogSignal[OUT_VL80_4TT_CURRENT_A] =
        static_cast<float>(oil_pump->getCurrentA());

    analogSignal[OUT_VL80_4TT_ACTIVE_POWER_W] =
        static_cast<float>(oil_pump->getActivePowerW());

    analogSignal[OUT_VL80_4TT_APPARENT_POWER_VA] =
        static_cast<float>(oil_pump->getApparentPowerVA());

    analogSignal[OUT_VL80_4TT_POWER_FACTOR] =
        static_cast<float>(oil_pump->getPowerFactor());

    analogSignal[OUT_VL80_4TT_SPEED_RPM] =
        static_cast<float>(oil_pump->getSpeedRPM());

    analogSignal[OUT_VL80_4TT_SLIP] =
        static_cast<float>(oil_pump->getSlip());

    analogSignal[OUT_VL80_4TT_MOTOR_TORQUE_NM] =
        static_cast<float>(oil_pump->getElectromagneticTorqueNm());

    analogSignal[OUT_VL80_4TT_PUMP_TORQUE_NM] =
        static_cast<float>(oil_pump->getPumpLoadTorqueNm());

    analogSignal[OUT_VL80_4TT_HYDRAULIC_POWER_W] =
        static_cast<float>(oil_pump->getHydraulicPowerW());

    analogSignal[OUT_VL80_4TT_FLOW_M3H] =
        static_cast<float>(oil_pump->getFlowM3h());

    analogSignal[OUT_VL80_4TT_HEAD_M] =
        static_cast<float>(oil_pump->getHeadM());

    analogSignal[OUT_VL80_4TT_OIL_VISCOSITY_CST] =
        static_cast<float>(oil_pump->getOilViscosityCSt());

    analogSignal[OUT_VL80_4TT_VISC_TORQUE_FACTOR] =
        static_cast<float>(oil_pump->getViscosityTorqueFactor());

    analogSignal[OUT_VL80_4TT_MOTOR_WINDING_C] =
        static_cast<float>(oil_pump->getMotorWindingTemperatureC());

    analogSignal[OUT_VL80_4TT_STATOR_COPPER_LOSS_W] =
        static_cast<float>(oil_pump->getStatorCopperLossW());

    analogSignal[OUT_VL80_4TT_MOTOR_LOSS_W] =
        static_cast<float>(oil_pump->getMotorLossW());

    analogSignal[OUT_VL80_4TT_OVERLOAD_RATIO] =
        static_cast<float>(oil_pump->getOverloadRatio());

    analogSignal[OUT_VL80_4TT_STALLED] =
        oil_pump->isMotorStalled() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_4TT_BELOW_SPEC_TEMP] =
        oil_pump->isOilTemperatureBelowPumpSpec() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_4TT_BELOW_MINUS30_FORBIDDEN] =
        oil_pump->isColdStartForbidden() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TRT153_THERMAL_LEVEL] =
        static_cast<float>(trt153->getThermalLevel());

    analogSignal[OUT_VL80_TRT155_THERMAL_LEVEL] =
        static_cast<float>(trt155->getThermalLevel());

    analogSignal[OUT_VL80_TRT153_CURRENT_MULTIPLE] =
        static_cast<float>(trt153->getCurrentMultiple());

    analogSignal[OUT_VL80_TRT155_CURRENT_MULTIPLE] =
        static_cast<float>(trt155->getCurrentMultiple());

    analogSignal[OUT_VL80_TRT153_TRIPPED] =
        trt153->isTripped() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TRT155_TRIPPED] =
        trt155->isTripped() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TRT_CHAIN_OK] =
        (trt153->isContactClosed() && trt155->isContactClosed()) ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TRT_MIN_EST_TRIP_TIME_S] =
        static_cast<float>(std::min(
            trt153->getEstimatedTripTimeS(),
            trt155->getEstimatedTripTimeS()));

    analogSignal[OUT_VL80_TRT_MANUAL_RESET_AVAILABLE] =
        (trt153->isManualResetAvailable() || trt155->isManualResetAvailable())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_4TT_MOTOR_TO_OIL_W] =
        static_cast<float>(oil_pump->getMotorToOilHeatW());
}
