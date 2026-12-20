#include <vehicle-control-signals-container.h>
#include <cmath>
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
int main() {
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
