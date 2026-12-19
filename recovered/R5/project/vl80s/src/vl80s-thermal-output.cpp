#include "vl80s.h"

#include "vl80-brake-resistor.h"
#include "vl80-smoothing-reactor.h"
#include "vl80-thermal-node.h"
#include "vl80-transition-reactor.h"

#include <vl80-out-signals.h>

void VL80s::stepThermalOutput()
{
    analogSignal[OUT_VL80_THERM_AMBIENT_C] =
        static_cast<float>(
            ted_thermal[0]
                ->getAmbientTemperatureC());

    analogSignal[OUT_VL80_THERM_ANY_WARNING] =
        thermal_warning_any ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_ANY_CRITICAL] =
        thermal_critical_any ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_ANY_COOLING_FAULT] =
        thermal_cooling_fault_any ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_POWER_LIMIT_FACTOR] =
        static_cast<float>(
            thermal_power_limit_factor);

    analogSignal[OUT_VL80_THERM_POWER_LIMIT_REQUESTED] =
        thermal_power_limit_requested ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_TRACTION_HEALTHY] =
        traction_thermal_healthy ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_RT_HEALTHY] =
        rheostatic_thermal_healthy ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_TOTAL_LOSS_KW] =
        static_cast<float>(
            thermal_total_loss_w /
            1000.0);

    analogSignal[OUT_VL80_THERM_TOTAL_COOLING_KW] =
        static_cast<float>(
            thermal_total_cooling_w /
            1000.0);

    // ----------------------------------------------------------
    // TED1..TED4: 7 signals each.
    // ----------------------------------------------------------
    for (size_t i = 0; i < ted_thermal.size(); ++i)
    {
        const size_t base =
            OUT_VL80_THERM_TED1_TEMP_C +
            i * 7;

        VL80ThermalNode *n =
            ted_thermal[i];

        analogSignal[base + 0] =
            static_cast<float>(
                n->getTemperatureC());

        analogSignal[base + 1] =
            static_cast<float>(
                n->getLossPower());

        analogSignal[base + 2] =
            static_cast<float>(
                n->getCoolingPower());

        analogSignal[base + 3] =
            static_cast<float>(
                n->getForcedCoolingFactor());

        analogSignal[base + 4] =
            n->isWarning() ? 1.0f : 0.0f;

        analogSignal[base + 5] =
            n->isCritical() ? 1.0f : 0.0f;

        analogSignal[base + 6] =
            static_cast<float>(
                n->getThermalHealth());
    }

    // ----------------------------------------------------------
    // VU61/VU62: 8 signals each.
    // ----------------------------------------------------------
    for (size_t i = 0; i < vu_thermal.size(); ++i)
    {
        const size_t base =
            OUT_VL80_THERM_VU61_TEMP_C +
            i * 8;

        VL80ThermalNode *n =
            vu_thermal[i];

        analogSignal[base + 0] =
            static_cast<float>(
                n->getTemperatureC());

        analogSignal[base + 1] =
            static_cast<float>(
                n->getLossPower());

        analogSignal[base + 2] =
            static_cast<float>(
                n->getCoolingPower());

        analogSignal[base + 3] =
            static_cast<float>(
                n->getForcedCoolingFactor());

        analogSignal[base + 4] =
            static_cast<float>(
                n->getOutletAirRiseC());

        analogSignal[base + 5] =
            n->isOutletLimitExceeded()
            ? 1.0f : 0.0f;

        analogSignal[base + 6] =
            n->isWarning() ? 1.0f : 0.0f;

        analogSignal[base + 7] =
            n->isCritical() ? 1.0f : 0.0f;
    }

    // ----------------------------------------------------------
    // PRA-48.
    // ----------------------------------------------------------
    analogSignal[OUT_VL80_THERM_PRA_TEMP_C] =
        static_cast<float>(
            pra_thermal->getTemperatureC());

    analogSignal[OUT_VL80_THERM_PRA_LOSS_W] =
        static_cast<float>(
            pra_thermal->getLossPower());

    analogSignal[OUT_VL80_THERM_PRA_COOLING_W] =
        static_cast<float>(
            pra_thermal->getCoolingPower());

    analogSignal[OUT_VL80_THERM_PRA_WARNING] =
        pra_thermal->isWarning() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_PRA_CRITICAL] =
        pra_thermal->isCritical() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_PRA_HEALTH] =
        static_cast<float>(
            pra_thermal->getThermalHealth());

    analogSignal[OUT_VL80_THERM_PRA_LEFT_R_OHM] =
        static_cast<float>(
            transition_reactor[VU1]
                ->getResistance());

    analogSignal[OUT_VL80_THERM_PRA_RIGHT_R_OHM] =
        static_cast<float>(
            transition_reactor[VU2]
                ->getResistance());

    // ----------------------------------------------------------
    // RS55/RS56: 8 signals each.
    // ----------------------------------------------------------
    for (size_t i = 0; i < rs_thermal.size(); ++i)
    {
        const size_t base =
            OUT_VL80_THERM_RS55_TEMP_C +
            i * 8;

        VL80ThermalNode *n =
            rs_thermal[i];

        analogSignal[base + 0] =
            static_cast<float>(
                n->getTemperatureC());

        analogSignal[base + 1] =
            static_cast<float>(
                n->getLossPower());

        analogSignal[base + 2] =
            static_cast<float>(
                n->getCoolingPower());

        analogSignal[base + 3] =
            static_cast<float>(
                n->getForcedCoolingFactor());

        analogSignal[base + 4] =
            static_cast<float>(
                smoothing_reactor[i]
                    ->getResistance());

        analogSignal[base + 5] =
            n->isWarning() ? 1.0f : 0.0f;

        analogSignal[base + 6] =
            n->isCritical() ? 1.0f : 0.0f;

        analogSignal[base + 7] =
            static_cast<float>(
                n->getThermalHealth());
    }

    // ----------------------------------------------------------
    // R11..R14: 8 signals each.
    // ----------------------------------------------------------
    for (size_t i = 0;
         i < brake_resistor_thermal.size();
         ++i)
    {
        const size_t base =
            OUT_VL80_THERM_R11_TEMP_C +
            i * 8;

        VL80ThermalNode *n =
            brake_resistor_thermal[i];

        analogSignal[base + 0] =
            static_cast<float>(
                n->getTemperatureC());

        analogSignal[base + 1] =
            static_cast<float>(
                n->getLossPower());

        analogSignal[base + 2] =
            static_cast<float>(
                n->getCoolingPower());

        analogSignal[base + 3] =
            static_cast<float>(
                n->getForcedCoolingFactor());

        analogSignal[base + 4] =
            static_cast<float>(
                n->getOutletAirTemperatureC());

        analogSignal[base + 5] =
            n->isOutletLimitExceeded()
            ? 1.0f : 0.0f;

        analogSignal[base + 6] =
            n->isWarning() ? 1.0f : 0.0f;

        analogSignal[base + 7] =
            n->isCritical() ? 1.0f : 0.0f;
    }

    analogSignal[OUT_VL80_THERM_BTR_OUTLET_ANY_LIMIT] =
        (brake_resistor_thermal[0]->isOutletLimitExceeded() ||
         brake_resistor_thermal[1]->isOutletLimitExceeded() ||
         brake_resistor_thermal[2]->isOutletLimitExceeded() ||
         brake_resistor_thermal[3]->isOutletLimitExceeded())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_VU_OUTLET_ANY_LIMIT] =
        (vu_thermal[0]->isOutletLimitExceeded() ||
         vu_thermal[1]->isOutletLimitExceeded())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_TED_ANY_CRITICAL] =
        (ted_thermal[0]->isCritical() ||
         ted_thermal[1]->isCritical() ||
         ted_thermal[2]->isCritical() ||
         ted_thermal[3]->isCritical())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_RS_ANY_CRITICAL] =
        (rs_thermal[0]->isCritical() ||
         rs_thermal[1]->isCritical())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_PRA_ANY_CRITICAL] =
        pra_thermal->isCritical()
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_BTR_ANY_CRITICAL] =
        (brake_resistor_thermal[0]->isCritical() ||
         brake_resistor_thermal[1]->isCritical() ||
         brake_resistor_thermal[2]->isCritical() ||
         brake_resistor_thermal[3]->isCritical())
        ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_THERM_BTR_AFTERCOOL_S] =
        static_cast<float>(
            brake_resistor_aftercool_remaining_s);

    analogSignal[OUT_VL80_THERM_BTR_AIR_PATH] =
        ((rheostatic_mode_active ||
          brake_resistor_aftercool_remaining_s > 0.0)
         ? 1.0f : 0.0f);

}
