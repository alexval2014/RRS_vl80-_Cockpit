#include "vl80s.h"

#include "dc-motor.h"
#include <vl80-out-signals.h>

#include <algorithm>

void VL80s::stepNB418K6ThermalOutput()
{
    double hottest_c = -273.15;
    double min_brush_height_mm = 1.0e9;
    double max_collector_wear_mm = 0.0;
    double max_spark_intensity = 0.0;
    double max_surface_speed_mps = 0.0;
    double max_contact_degradation = 0.0;
    double total_brush_loss_w = 0.0;
    double total_commutation_extra_loss_w = 0.0;
    double total_detailed_cooling_w = 0.0;
    double max_equivalent_distance_km = 0.0;

    bool brush_service_warning_any = false;
    bool brush_reject_any = false;
    bool collector_wear_warning_any = false;
    bool detailed_thermal_warning_any = false;
    bool detailed_thermal_critical_any = false;
    bool detailed_cooling_missing_any = false;

    for (size_t i = 0; i < traction_motor.size(); ++i)
    {
        DCMotor *m = traction_motor[i];
        const int base = OUT_VL80_NB418_TED1_ARMATURE_TEMP_C +
                         static_cast<int>(i) * 16;

        analogSignal[base + 0] = static_cast<float>(m->getArmatureTemperatureC());
        analogSignal[base + 1] = static_cast<float>(m->getFieldTemperatureC());
        analogSignal[base + 2] = static_cast<float>(m->getCommutationTemperatureC());
        analogSignal[base + 3] = static_cast<float>(m->getCollectorTemperatureC());
        analogSignal[base + 4] = static_cast<float>(m->getBrushTemperatureC());
        analogSignal[base + 5] = static_cast<float>(m->getCoolingAirFlowM3Min());
        analogSignal[base + 6] = static_cast<float>(m->getCoolingStaticPressureMmH2O());
        analogSignal[base + 7] = static_cast<float>(m->getBrushVoltageDropV());
        analogSignal[base + 8] = static_cast<float>(m->getBrushContactLossPower());
        analogSignal[base + 9] = static_cast<float>(m->getBrushHeightMm());
        analogSignal[base + 10] = static_cast<float>(m->getBrushWearMm());
        analogSignal[base + 11] = static_cast<float>(m->getCollectorWearMm());
        analogSignal[base + 12] = static_cast<float>(m->getBrushWearMultiplier());
        analogSignal[base + 13] = static_cast<float>(m->getSparkIntensity());
        analogSignal[base + 14] = static_cast<float>(m->getDetailedThermalHealth());
        analogSignal[base + 15] = static_cast<float>(m->getDetailedCoolingPowerW());

        hottest_c = std::max({hottest_c,
                              m->getArmatureTemperatureC(),
                              m->getFieldTemperatureC(),
                              m->getCommutationTemperatureC(),
                              m->getCollectorTemperatureC(),
                              m->getBrushTemperatureC()});
        min_brush_height_mm = std::min(min_brush_height_mm, m->getBrushHeightMm());
        max_collector_wear_mm = std::max(max_collector_wear_mm, m->getCollectorWearMm());
        max_spark_intensity = std::max(max_spark_intensity, m->getSparkIntensity());
        max_surface_speed_mps = std::max(max_surface_speed_mps, m->getCollectorSurfaceSpeedMps());
        max_contact_degradation = std::max(max_contact_degradation,
                                           1.0 - m->getBrushContactQuality());
        total_brush_loss_w += m->getBrushContactLossPower();
        total_commutation_extra_loss_w += m->getCommutationExtraLossPower();
        total_detailed_cooling_w += m->getDetailedCoolingPowerW();
        max_equivalent_distance_km = std::max(max_equivalent_distance_km,
                                              m->getEquivalentVehicleDistanceKm());

        brush_service_warning_any |= m->isBrushServiceWarning();
        brush_reject_any |= m->isBrushReject();
        collector_wear_warning_any |= m->isCollectorWearWarning();
        detailed_thermal_warning_any |= m->isDetailedThermalWarning();
        detailed_thermal_critical_any |= m->isDetailedThermalCritical();
        detailed_cooling_missing_any |= m->isDetailedCoolingMissing();
    }

    analogSignal[OUT_VL80_NB418_HOTTEST_NODE_TEMP_C] = static_cast<float>(hottest_c);
    analogSignal[OUT_VL80_NB418_MIN_BRUSH_HEIGHT_MM] = static_cast<float>(min_brush_height_mm);
    analogSignal[OUT_VL80_NB418_MAX_COLLECTOR_WEAR_MM] = static_cast<float>(max_collector_wear_mm);
    analogSignal[OUT_VL80_NB418_BRUSH_SERVICE_WARNING_ANY] = brush_service_warning_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_BRUSH_REJECT_ANY] = brush_reject_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_COLLECTOR_WEAR_WARNING_ANY] = collector_wear_warning_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_DETAILED_THERMAL_WARNING_ANY] = detailed_thermal_warning_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_DETAILED_THERMAL_CRITICAL_ANY] = detailed_thermal_critical_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_DETAILED_COOLING_MISSING_ANY] = detailed_cooling_missing_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_BRUSH_CONTACT_LOSS_TOTAL_W] = static_cast<float>(total_brush_loss_w);
    analogSignal[OUT_VL80_NB418_COMMUTATION_EXTRA_LOSS_TOTAL_W] = static_cast<float>(total_commutation_extra_loss_w);
    analogSignal[OUT_VL80_NB418_DETAILED_COOLING_TOTAL_W] = static_cast<float>(total_detailed_cooling_w);
    analogSignal[OUT_VL80_NB418_EQUIVALENT_DISTANCE_MAX_KM] = static_cast<float>(max_equivalent_distance_km);
    analogSignal[OUT_VL80_NB418_SPARK_INTENSITY_MAX] = static_cast<float>(max_spark_intensity);
    analogSignal[OUT_VL80_NB418_COLLECTOR_SURFACE_SPEED_MAX_MPS] = static_cast<float>(max_surface_speed_mps);
    analogSignal[OUT_VL80_NB418_CONTACT_DEGRADATION_MAX] = static_cast<float>(max_contact_degradation);
}
