// Compiled with the actual Trigger from the pinned upstream RRS revision.
#include <vl80-apparatus-sound.h>
#include <array>
#include <cassert>
#include <iostream>

int main()
{
    std::array<Trigger, 22> edges;
    std::array<bool, 22> initialized{};
    auto observe = [&](size_t i, bool available, bool state) {
        return vl80_audio::observeApparatus(edges[i], initialized[i], available, state);
    };
    auto counter = [](float signal) {
        return sound_state_t{}.soundFromSignal(signal).state;
    };
    for (size_t i = 0; i < edges.size(); ++i)
    {
        const bool initial = (i % 2) != 0;
        assert(observe(i, true, initial) == 0.0f);
        assert(initialized[i]);
        assert(counter(observe(i, true, initial)) == 0);
        // Repeated samples must not replay; changing edges advance 1,2,3,1.
        bool state = initial;
        for (char expected : {1, 2, 3, 1})
        {
            state = !state;
            const float event = observe(i, true, state);
            assert(counter(event) == expected);
            assert(observe(i, true, state) == event);
        }
        // Losing availability must discard the previous counter on return.
        assert(observe(i, false, state) == 0.0f);
        assert(!initialized[i]);
        assert(observe(i, true, !state) == 0.0f);
        assert(counter(observe(i, true, !state)) == 0);
        assert(counter(observe(i, true, state)) == 1);
    }
    const float prior = observe(21, true, true);
    observe(0, true, true);
    assert(observe(21, true, true) == prior);
    std::cout << "SOUND-07C: native Trigger, 22 mirrors, startup/hold/counter/wrap/reconnect/independence PASS\n";
}
