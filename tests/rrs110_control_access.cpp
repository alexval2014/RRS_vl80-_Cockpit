#include <vehicle-control-signals-container.h>
#include <cmath>
#include <vl80-controls.h>
#include <limits>
#include <stdexcept>
#include <iostream>
// Заменяем только исполнительные устройства; контейнер входов — upstream RRS.
struct PneumoAngleCock {
    bool target = false;
    void open() { target = true; }
    void close() { target = false; }
};
struct Hose {
    bool linked = false, connected = false;
    bool isLinked() const { return linked; }
    void connect() { connected = true; }
};
struct VL80s {
    static constexpr int COMMON = 1;
    PneumoAngleCock fwd, bwd;
    PneumoAngleCock *anglecock_bp_fwd = &fwd, *anglecock_bp_bwd = &bwd;
    Hose hf, hb;
    Hose *hose_bp_fwd = &hf, *hose_bp_bwd = &hb;
    void applyBpAnglecockControls();
    void initClientInputSignal(int slot, int id, float value) {
        if (slot != COMMON) throw std::runtime_error("wrong init slot");
        vc_inputs.setValue(slot, id, value);
    }
    void initBp() {
#include "generated_bp_init.inc"
    }
    static constexpr int CAB1 = 0;
    bool native_controls_ready = true;
    VehiclesControlSignalsContainer vc_inputs;
    float controlValue(int id, float fallback = 0) const;
    bool controlBool(int id, bool fallback = false) const;
};
#include "generated_control_access.inc"
struct Guard {
    static constexpr int COMMON = 1;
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
            for (int id : common_ids)
                if (id != missing) g.vc_inputs.addInput(common ? 0 : 1, id, vehicle_control_signal_t{});
            bool threw = false;
            try { g.validate(); } catch (const std::runtime_error &) { threw = true; }
            check(threw == (!expected && schema != 0));
            check(g.reached_hardware == expected && !g.native_controls_ready);
        };
        run(2,615,-1,false,true);
        for (int id : ids) run(2,615,id,false,false);
        for (int id : common_ids) run(2,615,id,false,false);
        for (int slot_count : {0,1,3}) run(slot_count,615,-1,false,false);
        for (int schema : {-1,614,616,0}) run(2,schema,-1,false,false);
        run(2,615,-1,true,false);
    }
}
void testBp() {
    auto check = [](bool ok) { if (!ok) throw std::runtime_error("BP command mismatch"); };
    for (int mask = 0; mask < 4; ++mask) {
        VL80s m;
        m.vc_inputs.setCabinesNumber(2);
        for (int id : common_ids) m.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
        m.hf.linked = (mask & 1) != 0;
        m.hb.linked = (mask & 2) != 0;
        m.initBp();
        check(m.fwd.target == m.hf.linked && m.bwd.target == m.hb.linked);
        check(m.hf.connected == m.hf.linked && m.hb.connected == m.hb.linked);
        check(m.vc_inputs.getValue(1, 141) == float(m.hf.linked));
        check(m.vc_inputs.getValue(1, 142) == float(m.hb.linked));
        m.applyBpAnglecockControls();
        check(m.fwd.target == m.hf.linked && m.bwd.target == m.hb.linked);
        for (float v : {0.f, .5f, .51f, 1.f}) {
            m.vc_inputs.setValue(1, 141, v);
            m.vc_inputs.setValue(1, 142, 1.f-v);
            m.applyBpAnglecockControls();
            check(m.fwd.target == (v > .5f));
            check(m.bwd.target == (1.f-v > .5f));
        }
        m.vc_inputs.setValue(1, 141, std::numeric_limits<float>::quiet_NaN());
        m.vc_inputs.setValue(1, 142, std::numeric_limits<float>::infinity());
        m.applyBpAnglecockControls();
        check(m.fwd.target && !m.bwd.target);
        m.vc_inputs.addInput(0, 141, vehicle_control_signal_t{});
        m.vc_inputs.setValue(1, 141, 0.f);
        m.applyBpAnglecockControls();
        check(m.fwd.target); // двойное назначение не меняет уставку
        m.native_controls_ready = false;
        m.vc_inputs.setValue(1, 142, 1.f);
        m.applyBpAnglecockControls();
        check(!m.bwd.target);
    }
}
int main() {
    testBp();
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
