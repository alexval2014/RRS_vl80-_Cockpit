#include "vl80s.h"

#include "vl80-safety-device.h"
#include "vl80-sl2m.h"

#include <vl80-out-signals.h>

#include <ALSN-coil.h>
#include <ALSN-decoder.h>
#include <automatic-train-stop.h>

void VL80s::stepSafetyOutput()
{
    analogSignal[OUT_VL80_ALSN_COIL_CODE] =
        static_cast<float>(static_cast<int>(coil_ALSN->getCode()));

    analogSignal[OUT_VL80_ALSN_DECODED_CODE] =
        static_cast<float>(static_cast<int>(alsn_decoder->getCode()));

    analogSignal[OUT_VL80_ALSN_CARRIER_HZ] =
        static_cast<float>(coil_ALSN->getFrequency());

    analogSignal[OUT_VL80_ALSN_NEXT_SIGNAL_DISTANCE_M] =
        static_cast<float>(coil_ALSN->getNextSignalDistance());

    analogSignal[OUT_VL80_LS_WHITE] = safety_device->getWhiteLamp();
    analogSignal[OUT_VL80_LS_RED] = safety_device->getRedLamp();
    analogSignal[OUT_VL80_LS_RED_YELLOW] = safety_device->getRedYellowLamp();
    analogSignal[OUT_VL80_LS_YELLOW] = safety_device->getYellowLamp();
    analogSignal[OUT_VL80_LS_GREEN] = safety_device->getGreenLamp();
    analogSignal[OUT_VL80_PSS] = safety_device->getStatePSS();

    analogSignal[OUT_VL80_EPK_KEY_INSERTED] =
        epk->isKey() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_EPK_KEY_ON] =
        epk->isKeyOn() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_EPK_POWERED] =
        epk->isPowered() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_EPK_WHISTLE] =
        epk->isWhistle() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_EPK_EMERGENCY_BRAKE] =
        epk->getEmergencyBrakeContact() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_EPK_FL_FLOW_M3S] =
        static_cast<float>(epk->getFLflow());
    analogSignal[OUT_VL80_EPK_BP_FLOW_M3S] =
        static_cast<float>(epk->getBPflow());

    analogSignal[OUT_VL80_RB] = rb_state ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_RBP] = rbp_state ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_RBS] = rbs_state ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_SPEEDOMETER_KMH] =
        static_cast<float>(speed_meter->getVelocity() * Physics::kmh);
    analogSignal[OUT_VL80_SPEEDOMETER_SHAFT_TURNS] =
        speed_meter->getShaftPos();
    analogSignal[OUT_VL80_SPEEDOMETER_ARROW_REL] =
        speed_meter->getArrowPos();
}
