#include "vl80-thermal-relay-trt.h"

namespace
{
struct TripPoint
{
    double multiple;
    double seconds;
};

constexpr TripPoint CURVE[] = {
    // SOURCE / midpoint of documented ranges where available.
    {1.10, 3600.0},  // documented no-trip horizon is at least about one hour
    {1.35, 1200.0},  // modern TRT documentation: <=20 min
    {2.00,   70.0},  // 60..80 s
    {3.00,   25.0},  // 20..30 s
    {6.00,    6.0},  // 5..7 s, compatible with 54 A / TRT-121 test point
};

static double logInterpolate(double x,
                             double x1,
                             double y1,
                             double x2,
                             double y2)
{
    const double f = std::clamp((x - x1) / (x2 - x1), 0.0, 1.0);
    const double ly = std::log(y1) + (std::log(y2) - std::log(y1)) * f;
    return std::exp(ly);
}
}

void VL80ThermalRelayTRT::resetCold()
{
    tripped = false;
    thermal_level = 0.0;
    current_a = 0.0;
    effective_nominal_current_a = params.nominal_current_a;
    current_multiple = 0.0;
    estimated_trip_time_s = 1.0e9;
}

double VL80ThermalRelayTRT::tripTimeFromColdSeconds(double multiple)
{
    if (multiple <= 1.0)
        return 1.0e9;

    if (multiple < CURVE[0].multiple)
        return 1.0e9;

    for (size_t i = 0; i + 1 < sizeof(CURVE) / sizeof(CURVE[0]); ++i)
    {
        if (multiple <= CURVE[i + 1].multiple)
        {
            return logInterpolate(
                multiple,
                CURVE[i].multiple,
                CURVE[i].seconds,
                CURVE[i + 1].multiple,
                CURVE[i + 1].seconds);
        }
    }

    // Above the 6x documented point continue with a conservative I^2-like law.
    const double seconds = CURVE[4].seconds *
        std::pow(CURVE[4].multiple / multiple, 2.0);

    return std::max(seconds, 1.0);
}

void VL80ThermalRelayTRT::step(double current,
                                double ambient_c,
                                double dt)
{
    current_a = std::max(0.0, current);
    dt = std::max(0.0, dt);

    // SOURCE: setting increases by about 3.5% for every 10 C reduction
    // in ambient temperature and decreases similarly as ambient rises.
    const double ambient_factor = std::clamp(
        1.0 + params.current_setting_temp_coeff_per_c *
              (params.ambient_reference_c - ambient_c),
        0.70,
        1.30);

    effective_nominal_current_a =
        std::max(0.1, params.nominal_current_a * ambient_factor);

    current_multiple = current_a / effective_nominal_current_a;
    estimated_trip_time_s = tripTimeFromColdSeconds(current_multiple);

    if (current_multiple >= 1.10 && estimated_trip_time_s < 1.0e8)
    {
        thermal_level += dt / std::max(estimated_trip_time_s, 1.0);
    }
    else
    {
        // SOURCE-backed return scale, represented as linear bimetal cooling.
        thermal_level -= dt / std::max(params.auto_return_s, 1.0);
    }

    thermal_level = std::clamp(thermal_level, 0.0, 1.25);

    if (!tripped && thermal_level >= 1.0)
        tripped = true;

    // Self-return after sufficient cooling. K133 still cannot restart by itself
    // because stage 6.9C requires a fresh FAN3/FAN4 start edge.
    if (tripped && thermal_level <= 0.0)
        tripped = false;
}

bool VL80ThermalRelayTRT::tryManualReset()
{
    if (!tripped)
        return true;

    if (thermal_level > params.manual_reset_level)
        return false;

    tripped = false;
    thermal_level = 0.0;
    return true;
}
