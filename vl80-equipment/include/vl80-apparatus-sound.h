#ifndef VL80_APPARATUS_SOUND_H
#define VL80_APPARATUS_SOUND_H

#include <trigger.h>
#include <cmath>

namespace vl80_audio
{
// Read-only with respect to the physical apparatus. Only the sound mirror
// is modified. On initial observation/reappearance do not replay old edges.
inline float observeApparatus(Trigger &edge, bool &initialized,
                              bool available, bool state)
{
    if (!available)
    {
        initialized = false;
        return 0.0f;
    }

    if (!initialized)
    {
        // setInitState alone does not clear Trigger's previous play counter.
        edge = Trigger{};
        edge.setInitState(state);
        initialized = true;
        return 0.0f;
    }

    state ? edge.set() : edge.reset();
    return edge.getSoundSignal(Trigger::CHANGE_SOUND);
}

// Independent native event counters for power-on and power-off.
// The counters persist between samples so the sound manager can observe them.
class AuxiliaryPowerSound
{
public:
    void observe(bool available, bool powered, float volume = 1.0f)
    {
        if (!available)
        {
            initialized = false;
            start = sound_state_t{};
            stop = sound_state_t{};
            return;
        }
        if (!initialized)
        {
            previous = powered;
            initialized = true;
            return;
        }
        if (powered != previous)
        {
            if (powered)
            {
                start.volume = volume;
                start.play();
            }
            else
            {
                stop.volume = volume;
                stop.play();
            }
            previous = powered;
        }
    }

    float startSignal() const { return start.createSoundSignal(); }
    float stopSignal() const { return stop.createSoundSignal(); }

private:
    bool initialized = false;
    bool previous = false;
    sound_state_t start{};
    sound_state_t stop{};
};

// Exclusive speed-band selection for the independent wheel-clatter layer.
// No physical state is modified. Invalid speed silences the layer.
// Acoustic proxy: dissipated shoe friction power, not a physical feedback.
inline float brakeFrictionGain(double torque0, double omega0,
                               double torque1, double omega1)
{
    if (!std::isfinite(torque0) || !std::isfinite(omega0) ||
        !std::isfinite(torque1) || !std::isfinite(omega1))
        return 0.0f;
    const double power = std::abs(torque0 * omega0) +
                         std::abs(torque1 * omega1);
    if (!std::isfinite(power) || power <= 100.0)
        return 0.0f;
    // Provisional acoustic reference: 100 kW per bogie.
    return static_cast<float>(std::fmin(1.0, std::sqrt(power / 100000.0)));
}

// Audible wheel slide proxy; signed RRS slip = omega * radius - velocity.
inline float wheelSlideGain(double velocity, double omega, double radius)
{
    if (!std::isfinite(velocity) || !std::isfinite(omega) ||
        !std::isfinite(radius) || radius <= 0.0 || std::abs(velocity) < 0.5)
        return 0.0f;
    const double slip = omega * radius - velocity;
    if (!std::isfinite(slip)) return 0.0f;
    const double deficit = velocity > 0.0 ? -slip : slip;
    // Provisional acoustic deadband, not a physical adhesion threshold.
    const double threshold = std::fmax(0.5, 0.1 * std::abs(velocity));
    return static_cast<float>(std::fmin(1.0, std::fmax(0.0, (deficit - threshold) / 3.0)));
}

// Traction slip audio: require actual driving torque in wheel rotation direction.
inline float wheelSpinGain(double velocity, double omega, double radius, double torque)
{
    if (!std::isfinite(velocity) || !std::isfinite(omega) ||
        !std::isfinite(radius) || !std::isfinite(torque) ||
        radius <= 0.0 || omega == 0.0 || torque == 0.0 ||
        ((omega > 0.0) != (torque > 0.0)))
        return 0.0f;
    const double slip = omega * radius - velocity;
    if (!std::isfinite(slip)) return 0.0f;
    const double excess = omega > 0.0 ? slip : -slip;
    const double threshold = std::fmax(0.5, 0.1 * std::abs(velocity));
    return static_cast<float>(std::fmin(1.0, std::fmax(0.0, (excess - threshold) / 3.0)));
}

// Read-only SA3 audio observer. Force thresholds are acoustic calibration.
class CouplingSound {
public:
    void observe(bool available, bool coupled, double force, double shift)
    {
        if (!available || !std::isfinite(force) || !std::isfinite(shift)) {
            *this = CouplingSound{};
            return;
        }
        int next = load;
        if (shift > 0.0 && force > 10000.0) next = 1;
        else if (shift < 0.0 && force < -10000.0) next = -1;
        else if (std::abs(force) < 5000.0) next = 0;
        if (!initialized) {
            initialized = true; previous = coupled; load = next; return;
        }
        if (coupled != previous) {
            if (coupled) connect.play(); else disconnect.play();
        } else if (next != load && next != 0) {
            auto &event = next > 0 ? tension : compression;
            event.volume = static_cast<float>(std::fmin(0.999, std::abs(force)/100000.0));
            event.play();
        }
        previous = coupled; load = next;
    }
    float connectSignal() const { return connect.createSoundSignal(); }
    float disconnectSignal() const { return disconnect.createSoundSignal(); }
    float tensionSignal() const { return tension.createSoundSignal(); }
    float compressionSignal() const { return compression.createSoundSignal(); }
private:
    bool initialized = false, previous = false;
    int load = 0;
    sound_state_t connect{}, disconnect{}, tension{}, compression{};
};

// PneumoRelay mass balance: QPIPE = Qfill - Qatm, QFL = -Qfill.
inline float relayExhaustGain(double fl, double pipe)
{
    if (!std::isfinite(fl) || !std::isfinite(pipe)) return 0.0f;
    const double exhaust = -fl - pipe;
    if (!std::isfinite(exhaust) || exhaust <= 1e-6) return 0.0f;
    // Provisional acoustic reference in native flow units.
    return static_cast<float>(std::fmin(0.999, std::sqrt(exhaust / 0.005)));
}

class WheelClatterBand
{
public:
    static constexpr int count = 14;
    int observe(double kmh)
    {
        if (!std::isfinite(kmh)) { band = -1; return band; }
        kmh = std::abs(kmh);
        if (kmh < 4.5) { band = -1; return band; }
        if (band < 0 && kmh < 5.0) return band;
        int target = 0;
        while (target < count - 1 && kmh >= 10.0 * (target + 1))
            ++target;
        if (band >= 0 && target > band && kmh < 10.0 * (band + 1) + 0.5)
            return band;
        if (band > 0 && target < band && kmh >= 10.0 * band - 0.5)
            return band;
        band = target;
        return band;
    }
private:
    int band = -1;
};
}

#endif // VL80_APPARATUS_SOUND_H
