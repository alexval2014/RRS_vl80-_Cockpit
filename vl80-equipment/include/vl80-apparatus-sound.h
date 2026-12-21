#ifndef VL80_APPARATUS_SOUND_H
#define VL80_APPARATUS_SOUND_H

#include <trigger.h>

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
}

#endif // VL80_APPARATUS_SOUND_H
