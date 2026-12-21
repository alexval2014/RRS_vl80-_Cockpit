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
}

#endif // VL80_APPARATUS_SOUND_H
