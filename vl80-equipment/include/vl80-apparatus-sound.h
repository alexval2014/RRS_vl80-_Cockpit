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
