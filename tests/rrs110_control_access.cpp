#include <vehicle-control-signals-container.h>
#include <cmath>
#include <vl80-controls.h>
#include <limits>
#include <stdexcept>
#include <iostream>
struct VL80s {
    static constexpr int CAB1 = 0;
    bool native_controls_ready = true;
    VehiclesControlSignalsContainer vc_inputs;
    float controlValue(int id, float fallback = 0) const;
    bool controlBool(int id, bool fallback = false) const;
};
#include "generated_control_access.inc"
struct Guard {
    static constexpr int CAB1 = 0;
    int native_control_schema = 615;
    bool native_controls_ready = true;
    bool reached_hardware = false;
    VehiclesControlSignalsContainer vc_inputs;
    void validate() {
#include "generated_native_guard.inc"
        reached_hardware = true;
    }
};
#include "generated_native_profiles.inc"
void testGuard() {
    auto check = [](bool ok) { if (!ok) throw std::runtime_error("native preflight mismatch"); };
    for (const auto &ids : profiles) {
        auto run = [&](int slot_count, int schema, int missing, bool common, bool expected) {
            Guard g;
            g.native_control_schema = schema;
            g.vc_inputs.setCabinesNumber(slot_count);
            for (int id : ids)
                if (id != missing) g.vc_inputs.addInput(common ? 1 : 0, id, vehicle_control_signal_t{});
            bool threw = false;
            try { g.validate(); } catch (const std::runtime_error &) { threw = true; }
            check(threw == (!expected && schema != 0));
            check(g.reached_hardware == expected && !g.native_controls_ready);
        };
        run(2,615,-1,false,true);
        for (int id : ids) run(2,615,id,false,false);
        for (int slot_count : {0,1,3}) run(slot_count,615,-1,false,false);
        for (int schema : {-1,614,616,0}) run(2,schema,-1,false,false);
        run(2,615,-1,true,false);
    }
}
int main() {
    testGuard();
    VL80s m;
    auto check = [](bool ok) { if (!ok) throw std::runtime_error("control access mismatch"); };
    check(m.controlValue(100, 7) == 7);
    m.vc_inputs.setCabinesNumber(2);
    vehicle_control_signal_t signal{};
    m.vc_inputs.addInput(0, 100, signal);
    m.vc_inputs.addInput(1, 101, signal);
    check(m.controlValue(101, 7) == 7);
    check(m.controlValue(999, 7) == 7);
    for (float v : {0.f, .5f, .51f, 1.f, -1.f}) {
        m.vc_inputs.setValue(0, 100, v);
        check(m.controlValue(100, 7) == v);
        check(m.controlBool(100) == (v > .5f));
    }
    for (float v : {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity()}) {
        m.vc_inputs.setValue(0, 100, v);
        check(m.controlValue(100, 7) == 7);
        check(m.controlBool(100, true));
    }
    m.native_controls_ready = false;
    check(m.controlValue(100, 8) == 8);
    std::cout << "PASS: production control access with upstream container\n";
}
