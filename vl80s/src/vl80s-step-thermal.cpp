#include "vl80s.h"

#include "dc-motor.h"
#include "vl80-brake-resistor.h"
#include "vl80-rectifier.h"
#include "vl80-smoothing-reactor.h"
#include "vl80-thermal-node.h"
#include "vl80-transition-reactor.h"
#include "vl80-trac-transformer.h"
#include "vl80-oil-pump.h"

#include <motor-fan-ac.h>

#include <algorithm>

void VL80s::stepThermalPower(const double &t,
                             const double &dt)
{
    // ----------------------------------------------------------
    // Cooling air routing.
    //
    // MV1 -> TED1/TED2
    // MV2 -> TED3/TED4
    //
    // Traction:
    // MV3 -> VU61 + RS55 + transformer half
    // MV4 -> VU62 + RS56 + transformer half
    //
    // Rheostatic braking:
    // MV3 -> R11/R12
    // MV4 -> R13/R14
    // ----------------------------------------------------------
    const bool fan1_ready =
        motor_fans[FAN1_IDX]->isReady();

    const bool fan2_ready =
        motor_fans[FAN2_IDX]->isReady();

    const bool fan3_ready =
        motor_fans[FAN3_IDX]->isReady();

    const bool fan4_ready =
        motor_fans[FAN4_IDX]->isReady();

    // Source operating instructions require 1–2 minutes of
    // brake-resistor cooling after leaving RT before restoring
    // the traction airflow path. Thermal stage uses 120 s.
    if (rheostatic_mode_active)
    {
        brake_resistor_aftercool_remaining_s =
            brake_resistor_aftercool_time_s;
    }
    else
    {
        brake_resistor_aftercool_remaining_s =
            std::max(
                0.0,
                brake_resistor_aftercool_remaining_s -
                std::max(0.0, dt));
    }

    const bool brake_air_path =
        rheostatic_mode_active ||
        (brake_resistor_aftercool_remaining_s > 0.0);

    const bool traction_air_path =
        !brake_air_path;

    // ----------------------------------------------------------
    // 6.9B: ODCE-5000/25B thermal-hydraulic model.
    // The pump already provides dynamic 4TT-63/10 flow (stage 6.2).
    // The fan/duct state is the same one used by 6.7, including RT
    // brake-resistor aftercool that temporarily removes transformer air.
    // ----------------------------------------------------------
    traction_transformer->setOilPumpHydraulicState(
        oil_pump->isPowered(),
        oil_pump->isReady(),
        oil_pump->getFlowM3h());

    traction_transformer->setRadiatorAirState(
        traction_air_path,
        fan3_ready,
        fan4_ready);

    traction_transformer->stepThermal(t, dt);

    // ----------------------------------------------------------
    // 1. NB-418K6, four motors.
    // STAGE 6.10B DETAILED NB-418K6 THERMAL
    // MV1 -> TED1/TED2, MV2 -> TED3/TED4. Source nominal airflow is
    // 105 m3/min per NB-418K6 at about 165 mm H2O static pressure.
    for (size_t i = 0; i < traction_motor.size(); ++i)
    {
        const bool fan_ready = (i < 2) ? fan1_ready : fan2_ready;
        const double airflow_m3_min = fan_ready ? 105.0 : 0.0;
        const double ambient_c = ted_thermal[i]->getAmbientTemperatureC();

        traction_motor[i]->stepDetailedThermal(
            dt, ambient_c, airflow_m3_min);

        // Legacy Stage-6.7 node remains allocated only as an ambient/config
        // carrier. It is deliberately not stepped as a second motor model.
        ted_thermal[i]->setLossPower(0.0);
        ted_thermal[i]->setForcedCoolingFactor(0.0);
    }

    // 2. Traction rectifiers VU61/VU62.
    // ----------------------------------------------------------
    const std::array<bool, 2> vu_fan =
    {
        fan3_ready && traction_air_path,
        fan4_ready && traction_air_path
    };

    for (size_t i = 0; i < vu_thermal.size(); ++i)
    {
        // During RT the traction VUK is not in the active power path.
        const double loss =
            rheostatic_mode_active
            ? 0.0
            : traction_rectifier[i]
                  ->getLossPower();

        vu_thermal[i]->setLossPower(loss);

        vu_thermal[i]->setForcedCoolingFactor(
            vu_fan[i] ? 1.0 : 0.0);

        vu_thermal[i]->step(t, dt);
    }

    // ----------------------------------------------------------
    // 3. PRA-48, one thermal assembly for both branches.
    // Natural-air cooled.
    // ----------------------------------------------------------
    double pra_loss = 0.0;

    if (!rheostatic_mode_active)
    {
        for (auto *pra : transition_reactor)
            pra_loss += pra->getLossPower();
    }

    pra_thermal->setLossPower(
        pra_loss);

    pra_thermal->setForcedCoolingFactor(0.0);
    pra_thermal->step(t, dt);

    for (auto *pra : transition_reactor)
    {
        pra->setTemperatureC(
            pra_thermal->getTemperatureC());
    }

    // ----------------------------------------------------------
    // 4. RS55/RS56.
    // ----------------------------------------------------------
    for (size_t i = 0; i < rs_thermal.size(); ++i)
    {
        const double loss =
            rheostatic_mode_active
            ? 0.0
            : smoothing_reactor[i]
                  ->getThermalLossPower();

        rs_thermal[i]->setLossPower(loss);

        rs_thermal[i]->setForcedCoolingFactor(
            vu_fan[i] ? 1.0 : 0.0);

        rs_thermal[i]->step(t, dt);

        smoothing_reactor[i]
            ->setTemperatureC(
                rs_thermal[i]
                    ->getTemperatureC());
    }

    // ----------------------------------------------------------
    // 5. BTR-171: R11..R14.
    // ----------------------------------------------------------
    for (size_t i = 0;
         i < brake_resistor_thermal.size();
         ++i)
    {
        const bool fan_ready =
            (i < 2)
            ? fan3_ready
            : fan4_ready;

        const double cooling =
            (fan_ready && brake_air_path)
            ? 1.0
            : 0.0;

        // После выхода из РТ генерация тепла прекращается,
        // но принудительное охлаждение БТР продолжается по aftercool.
        const double loss =
            rheostatic_mode_active
            ? brake_resistor[i]->getPower()
            : 0.0;

        brake_resistor_thermal[i]
            ->setLossPower(loss);

        brake_resistor_thermal[i]
            ->setForcedCoolingFactor(
                cooling);

        brake_resistor_thermal[i]
            ->step(t, dt);

        brake_resistor[i]->setTemperatureC(
            brake_resistor_thermal[i]
                ->getTemperatureC());
    }

    // ----------------------------------------------------------
    // Aggregated state. 6.7 intentionally does NOT invent
    // automatic locomotive thermal relays where source material
    // does not show them. These flags request load reduction and
    // are exposed to diagnostics / future protection logic.
    // ----------------------------------------------------------
    thermal_total_loss_w = 0.0;
    thermal_total_cooling_w = 0.0;

    thermal_warning_any = false;
    thermal_critical_any = false;
    thermal_cooling_fault_any = false;
    thermal_outlet_limit_any = false;

    thermal_power_limit_factor = 1.0;

    const auto accumulate =
        [this](VL80ThermalNode *node)
    {
        thermal_total_loss_w +=
            node->getLossPower();

        thermal_total_cooling_w +=
            node->getCoolingPower();

        thermal_warning_any =
            thermal_warning_any ||
            node->isWarning();

        thermal_critical_any =
            thermal_critical_any ||
            node->isCritical();

        thermal_cooling_fault_any =
            thermal_cooling_fault_any ||
            node->isCoolingMissing();

        thermal_outlet_limit_any =
            thermal_outlet_limit_any ||
            node->isOutletLimitExceeded();

        thermal_power_limit_factor =
            std::min(
                thermal_power_limit_factor,
                node->getThermalHealth());
    };

    // STAGE 6.10B DETAILED TED AGGREGATE
    for (auto *motor : traction_motor)
    {
        thermal_total_loss_w += motor->getInternalLossPower();
        thermal_total_cooling_w += motor->getDetailedCoolingPowerW();
        thermal_warning_any = thermal_warning_any || motor->isDetailedThermalWarning();
        thermal_critical_any = thermal_critical_any || motor->isDetailedThermalCritical();
        thermal_cooling_fault_any = thermal_cooling_fault_any || motor->isDetailedCoolingMissing();
        thermal_power_limit_factor = std::min(
            thermal_power_limit_factor, motor->getDetailedThermalHealth());
    }

    for (auto *node : vu_thermal)
        accumulate(node);

    accumulate(pra_thermal);

    for (auto *node : rs_thermal)
        accumulate(node);

    for (auto *node : brake_resistor_thermal)
        accumulate(node);

    traction_thermal_healthy =
        !thermal_critical_any &&
        !vu_thermal[0]->isOutletLimitExceeded() &&
        !vu_thermal[1]->isOutletLimitExceeded();

    rheostatic_thermal_healthy =
        !thermal_critical_any &&
        !brake_resistor_thermal[0]->isOutletLimitExceeded() &&
        !brake_resistor_thermal[1]->isOutletLimitExceeded() &&
        !brake_resistor_thermal[2]->isOutletLimitExceeded() &&
        !brake_resistor_thermal[3]->isOutletLimitExceeded();

    thermal_power_limit_requested =
        thermal_critical_any ||
        thermal_outlet_limit_any ||
        (thermal_power_limit_factor < 0.25);
}
