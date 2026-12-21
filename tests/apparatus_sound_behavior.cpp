// Compiled with the actual Trigger from the pinned upstream RRS revision.
#include <vl80-apparatus-sound.h>
#include <array>
#include <cassert>
#include <iostream>

int main()
{
    std::array<Trigger, 26> edges;
    std::array<bool, 26> initialized{};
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
    // Separate START and STOP counters, no false event on initialization.
    std::array<vl80_audio::AuxiliaryPowerSound, 6> machines;
    for (auto &machine : machines)
    {
        machine.observe(true, true);
        assert(counter(machine.startSignal()) == 0);
        assert(counter(machine.stopSignal()) == 0);
        for (char expected : {1, 2, 3, 1})
        {
            machine.observe(true, false);
            assert(counter(machine.stopSignal()) == expected);
            const float stopped = machine.stopSignal();
            machine.observe(true, false);
            assert(machine.stopSignal() == stopped);
            machine.observe(true, true);
            assert(counter(machine.startSignal()) == expected);
            assert(machine.stopSignal() == stopped);
            const float started = machine.startSignal();
            machine.observe(true, true);
            assert(machine.startSignal() == started);
        }
        machine.observe(false, false);
        assert(counter(machine.startSignal()) == 0);
        assert(counter(machine.stopSignal()) == 0);
        machine.observe(true, false);
        assert(counter(machine.stopSignal()) == 0);
        machine.observe(true, true);
        assert(counter(machine.startSignal()) == 1);
    }
    machines[0].observe(true, false);
    assert(counter(machines[0].stopSignal()) == 1);
    assert(counter(machines[1].stopSignal()) == 0);
    assert(vl80_audio::brakeFrictionGain(1000, 0, 1000, 0) == 0.0f);
    assert(vl80_audio::brakeFrictionGain(0, 20, 0, 20) == 0.0f);
    assert(vl80_audio::brakeFrictionGain(1000, 10, 1000, 10) > 0.4f);
    assert(vl80_audio::brakeFrictionGain(1000, -10, 1000, -10) ==
           vl80_audio::brakeFrictionGain(1000, 10, 1000, 10));
    assert(vl80_audio::brakeFrictionGain(10000, 20, 10000, 20) == 1.0f);
    // Native codec contract: state, volume, pitch.
    const auto friction = sound_state_t{}.soundFromSignal(
        sound_state_t::createSoundSignal(true, 0.25f, 1.0f));
    assert(friction.state == 1 && std::abs(friction.volume - 0.25f) < 0.001f);
    assert(std::abs(friction.pitch - 1.0f) < 0.001f);
    const auto compressor = sound_state_t{}.soundFromSignal(
        sound_state_t::createSoundSignal(true, 0.999f, 1.25f));
    assert(compressor.state == 1 && compressor.volume > 0.99f);
    assert(std::abs(compressor.pitch - 1.25f) < 0.001f);
    assert(vl80_audio::wheelSlideGain(10, 20, 0.5) == 0.0f);
    assert(vl80_audio::wheelSlideGain(10, 19.9, 0.5) == 0.0f);
    assert(vl80_audio::wheelSlideGain(10, 24, 0.5) == 0.0f);
    assert(vl80_audio::wheelSlideGain(10, 0, 0.5) == 1.0f);
    assert(vl80_audio::wheelSlideGain(-10, 0, 0.5) == 1.0f);
    assert(vl80_audio::wheelSlideGain(0, 20, 0.5) == 0.0f);
    assert(vl80_audio::wheelSlideGain(10, 16, 0.5) > 0.0f);
    assert(vl80_audio::wheelSlideGain(10, 16, 0.5) ==
           vl80_audio::wheelSlideGain(-10, -16, 0.5));
    assert(vl80_audio::wheelSlideGain(10, 0, 0) == 0.0f);
    assert(vl80_audio::wheelSpinGain(10, 20, 0.5, 1000) == 0.0f);
    assert(vl80_audio::wheelSpinGain(10, 20.1, 0.5, 1000) == 0.0f);
    assert(vl80_audio::wheelSpinGain(10, 30, 0.5, 1000) == 1.0f);
    assert(vl80_audio::wheelSpinGain(-10, -30, 0.5, -1000) == 1.0f);
    assert(vl80_audio::wheelSpinGain(0, 10, 0.5, 1000) == 1.0f);
    assert(vl80_audio::wheelSpinGain(10, 30, 0.5, -1000) == 0.0f);
    assert(vl80_audio::wheelSpinGain(10, 30, 0.5, 0) == 0.0f);
    assert(vl80_audio::wheelSpinGain(10, 10, 0.5, 1000) == 0.0f);
    vl80_audio::CouplingSound sa3;
    auto eventCount = [](float signal) { return sound_state_t{}.soundFromSignal(signal).state; };
    sa3.observe(true, true, 20000, 0.01);
    assert(eventCount(sa3.connectSignal()) == 0 && eventCount(sa3.tensionSignal()) == 0);
    sa3.observe(true, true, 0, 0);
    sa3.observe(true, true, -20000, -0.01);
    assert(eventCount(sa3.compressionSignal()) == 1);
    sa3.observe(true, true, -30000, -0.02);
    assert(eventCount(sa3.compressionSignal()) == 1);
    sa3.observe(true, true, 20000, 0.01);
    assert(eventCount(sa3.tensionSignal()) == 1);
    sa3.observe(true, false, 0, 0);
    assert(eventCount(sa3.disconnectSignal()) == 1);
    sa3.observe(true, true, -20000, -0.01);
    assert(eventCount(sa3.connectSignal()) == 1 && eventCount(sa3.compressionSignal()) == 1);
    sa3.observe(false, false, 0, 0);
    assert(eventCount(sa3.connectSignal()) == 0);
    assert(vl80_audio::relayExhaustGain(-0.003, 0.003) == 0.0f);
    assert(vl80_audio::relayExhaustGain(0.003, -0.003) == 0.0f);
    assert(vl80_audio::relayExhaustGain(0, 0) == 0.0f);
    assert(vl80_audio::relayExhaustGain(0, -0.001) > 0.0f);
    assert(vl80_audio::relayExhaustGain(0, -0.01) > 0.99f);
    vl80_audio::WheelClatterBand clatter;
    assert(clatter.observe(0.0) == -1);
    assert(clatter.observe(4.9) == -1);
    assert(clatter.observe(-5.0) == 0);
    assert(clatter.observe(10.2) == 0);
    assert(clatter.observe(10.5) == 1);
    assert(clatter.observe(9.8) == 1);
    assert(clatter.observe(9.4) == 0);
    assert(clatter.observe(140.0) == 13);
    assert(clatter.observe(-160.0) == 13);
    assert(clatter.observe(0.0) == -1);
    for (int i = 0; i < 14; ++i)
    {
        assert(clatter.observe(0.0) == -1);
        assert(clatter.observe(i == 0 ? 7.0 : i * 10.0 + 5.0) == i);
    }
    vl80_audio::AuxiliaryPowerSound horn;
    horn.observe(true, false, 0.0f);
    horn.observe(true, true, 0.5f);
    assert(counter(horn.startSignal()) == 1);
    assert(sound_state_t{}.soundFromSignal(horn.startSignal()).volume > 0.4f);
    horn.observe(true, false, 0.25f);
    assert(counter(horn.stopSignal()) == 1);
    assert(sound_state_t{}.soundFromSignal(horn.stopSignal()).volume < 0.4f);
    std::cout << "SOUND-08A.4a: six independent auxiliary transition detectors PASS\\n";
    std::cout << "SOUND-07C: native Trigger, 26 mirrors, startup/hold/counter/wrap/reconnect/independence PASS\n";
}
