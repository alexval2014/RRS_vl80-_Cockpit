#ifndef VL80_THERMAL_RELAY_TRT_H
#define VL80_THERMAL_RELAY_TRT_H

#include <algorithm>
#include <cmath>
#include <cstddef>

/// Упрощённая физическая модель электротеплового реле серии ТРТ.
///
/// Этап 6.9D использует её для ТРТ-121 №153/155 мотор-насоса 4ТТ-63/10.
/// SOURCE-backed characteristics:
/// - I_nom = 9 A;
/// - test point 54 A (= 6 I_nom), 3..15 s;
/// - approximate cold trip curve: 2x -> 60..80 s, 3x -> 20..30 s,
///   6x -> 5..7 s;
/// - self return ~2..4 min; accelerated manual return ~1..1.5 min;
/// - current setting changes about 3.5% per 10 C ambient deviation.
///
/// The internal state is a normalized bimetal heating level 0..1+.
/// It is a simulation state, not a temperature in degrees C.
class VL80ThermalRelayTRT
{
public:
    struct Parameters
    {
        double nominal_current_a = 9.0;
        double ambient_reference_c = 40.0;
        double current_setting_temp_coeff_per_c = 0.0035;
        double auto_return_s = 180.0;
        double manual_return_s = 90.0;
        double manual_reset_level = 0.50;
    };

    VL80ThermalRelayTRT() = default;

    void setParameters(const Parameters &p) { params = p; }
    const Parameters &getParameters() const { return params; }

    void resetCold();
    void step(double current_a, double ambient_c, double dt);

    /// Simulates pressing the relay's manual return button.
    /// Returns true only when the bimetal has cooled enough for the
    /// accelerated return to be physically plausible.
    bool tryManualReset();

    bool isTripped() const { return tripped; }
    bool isContactClosed() const { return !tripped; }
    double getThermalLevel() const { return thermal_level; }
    double getCurrentA() const { return current_a; }
    double getEffectiveNominalCurrentA() const { return effective_nominal_current_a; }
    double getCurrentMultiple() const { return current_multiple; }
    double getEstimatedTripTimeS() const { return estimated_trip_time_s; }
    bool isManualResetAvailable() const { return tripped && thermal_level <= params.manual_reset_level; }

    static double tripTimeFromColdSeconds(double current_multiple);

private:
    Parameters params;

    bool tripped = false;
    double thermal_level = 0.0;
    double current_a = 0.0;
    double effective_nominal_current_a = 9.0;
    double current_multiple = 0.0;
    double estimated_trip_time_s = 1.0e9;
};

#endif // VL80_THERMAL_RELAY_TRT_H
