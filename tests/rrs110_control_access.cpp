#include <vehicle-control-signals-container.h>
#include <cmath>
#include <vl80-controls.h>
#include <limits>
#include <stdexcept>
#include <iostream>
#include <array>
#include <string>
// Заменяем только исполнительные устройства; контейнер входов — upstream RRS.
struct PneumoAngleCock {
    bool target = false;
    void open() { target = true; }
    void close() { target = false; }
};
struct PneumoShutoffValve {
    bool target = false;
    unsigned commands = 0;
    bool isOpened() const { return target; }
    void open() { ++commands; target = true; }
    void close() { ++commands; target = false; }
};
struct Hose {
    bool linked = false, connected = false;
    int phase = 0, command = -99;
    void setControl(std::nullptr_t) { phase = 1; }
    void setExternalState(int c) {
        if (phase != 1) throw std::runtime_error("hose: disable legacy before command");
        phase = 2; command = c;
    }
    void step(double, double) {
        if (phase != 2) throw std::runtime_error("hose: command before step");
        phase = 0;
    }
    bool isLinked() const { return linked; }
    void connect() { connected = true; }
};
using PneumoHose = Hose;
// Двойники отслеживают порядок вызовов, не имитируют физику SA3.
struct OperatingRod {
    int phase = 0, command = -99;
    double force = 0, output = 0;
    void setCouplingForce(double f) { phase = 1; force = f; }
    void setControl(std::nullptr_t) {
        if (phase != 1) throw std::runtime_error("rod: force before control");
        phase = 2;
    }
    void setExternalState(int c) {
        if (phase != 2) throw std::runtime_error("rod: disable legacy before command");
        phase = 3; command = c;
    }
    void step(double, double) {
        if (phase != 3) throw std::runtime_error("rod: command before step");
        phase = 4;
    }
    double getOperatingState() const {
        if (phase != 4) throw std::runtime_error("rod: step before output");
        return output;
    }
};
struct Coupling {
    double force = 0, state = 0;
    bool stepped = false;
    double getCurrentForce() const { return force; }
    void setCouplingOperatingState(double s) { state = s; stepped = false; }
    void step(double, double) { stepped = true; }
};

#include <QObject>
#include <QString>
#include <vector>
#include <algorithm>
#include <vl80-sme-signals.h>
// Only the Device boundary is substituted; connector methods are production code.
using state_vector_t = std::vector<double>;
struct LegacyKeyDevice {
    explicit LegacyKeyDevice(QObject*) {}
    QString name;
    std::vector<double> input_signals, output_signals;
    bool is_linked = false, legacy = true;
    void setControl(std::nullptr_t) { legacy = false; }
    bool getKeyState(int) const { return legacy; }
    bool isShift() const { return true; }
    bool isControl() const { return false; }
};
#include "generated_sme_header.inc"
#include "generated_sme_connector.inc"

// Boundary double records commands, not KM84 mechanical dynamics.
constexpr int BRAKE_POS_0 = 0, POS_0 = 1, REVERS_POS_0 = 1;
struct KM84Boundary {
    bool inserted = false;
    int revers = 1, main = 1;
    double brake = 0;
    unsigned insert_requests = 0;
    bool isReversHandle() const { return inserted; }
    void insertReversHandle(bool v) { if (v) ++insert_requests; inserted = v; }
    void setReversHandlePos(int v) { revers = v; }
    void setMainHandlePos(int v) { main = v; }
    void setBrakeHandlePos(int v) { brake = v; }
    void setBrakeHandleLevel(double v) { brake = v; }
};
struct VL80s {
    KM84Boundary km_boundary{};
    KM84Boundary *km = &km_boundary;
    void stepKM84Test() {
#include "generated_km84_routing.inc"
    }

    VL80SME front{}, rear{};
    VL80SME *sme_fwd = &front, *sme_bwd = &rear;
    void stepSMETest(double t, double dt) {
#include "generated_sme_routing.inc"
    }

    static constexpr int COMMON = 1;
    // Явная карта: 188 не является следующим ID после 146.
    static constexpr std::array<int, 7> cock_ids = {141, 142, 143, 144, 145, 146, 188};
    std::array<PneumoAngleCock, cock_ids.size()> cocks{};
    std::array<Hose, cock_ids.size()> hoses{};
    PneumoAngleCock *anglecock_bp_fwd = &cocks[0];
    Hose *hose_bp_fwd = &hoses[0];
    PneumoAngleCock *anglecock_bp_bwd = &cocks[1];
    Hose *hose_bp_bwd = &hoses[1];
    PneumoAngleCock *anglecock_fl_fwd = &cocks[2];
    Hose *hose_fl_fwd = &hoses[2];
    PneumoAngleCock *anglecock_fl_bwd = &cocks[3];
    Hose *hose_fl_bwd = &hoses[3];
    PneumoAngleCock *anglecock_bc_fwd = &cocks[4];
    Hose *hose_bc_fwd = &hoses[4];
    PneumoAngleCock *anglecock_bc_bwd = &cocks[5];
    Hose *hose_bc_bwd = &hoses[5];
    PneumoAngleCock *anglecock_il_bwd = &cocks[6];
    Hose *hose_il_bwd = &hoses[6];
    PneumoShutoffValve pant{}, ad_bp{}, ad_il{};
    PneumoShutoffValve *shutoff_pant = &pant, *shutoff_ad_bp = &ad_bp, *shutoff_ad_il = &ad_il;
    void applyAnglecockControls();
    void initShutoffControls();
    void applyShutoffControls();
    void initOperatingRodControls();
    int operatingRodCommand(int id) const;
    void initHoseControls();
    int hoseCommand(int id) const;
    void applyHoseControl(int id, PneumoHose *hose);
    OperatingRod rod_fwd{}, rod_bwd{};
    OperatingRod *oper_rod_fwd = &rod_fwd, *oper_rod_bwd = &rod_bwd;
    Coupling cfwd{}, cbwd{};
    Coupling *coupling_fwd = &cfwd, *coupling_bwd = &cbwd;
    double F_fwd = 0, F_bwd = 0;
    void stepCouplings(double t, double dt);
    void initClientInputSignal(int slot, int id, float value) {
        if (slot != COMMON) throw std::runtime_error("wrong init slot");
        vc_inputs.setValue(slot, id, value);
    }
    void initAnglecocks() {
#include "generated_anglecock_init.inc"
    }
    static constexpr int CAB1 = 0;
    bool native_controls_ready = true;
    VehiclesControlSignalsContainer vc_inputs;
    float controlValue(int id, float fallback = 0) const;
    bool controlBool(int id, bool fallback = false) const;
};
#include "generated_control_access.inc"
#include "generated_coupling_step.inc"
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
void testAnglecocks() {
    unsigned checks = 0;
    auto check = [&](bool ok) {
        ++checks;
        if (!ok) throw std::runtime_error("COMMON anglecock command mismatch");
    };
    // Полная таблица независимых начальных состояний семи рукавов.
    for (unsigned mask = 0; mask < (1u << VL80s::cock_ids.size()); ++mask) {
        VL80s m;
        m.vc_inputs.setCabinesNumber(2);
        for (int id : common_ids) m.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) m.hoses[i].linked = (mask & (1u << i)) != 0;
        m.initAnglecocks();
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) {
            check(m.cocks[i].target == m.hoses[i].linked);
            check(m.hoses[i].connected == m.hoses[i].linked);
            check(m.vc_inputs.getValue(1, VL80s::cock_ids[i]) == float(m.hoses[i].linked));
        }
        m.applyAnglecockControls();
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) check(m.cocks[i].target == m.hoses[i].linked);
        // По одному изменяем команды каждого крана; соседние уставки неизменны.
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) {
            for (float v : {0.f, .5f, .51f, 1.f}) {
                m.vc_inputs.setValue(1, VL80s::cock_ids[i], v);
                m.applyAnglecockControls();
                for (unsigned j = 0; j < VL80s::cock_ids.size(); ++j)
                    check(m.cocks[j].target == (i == j ? v > .5f : m.hoses[j].linked));
            }
            for (float v : {std::numeric_limits<float>::quiet_NaN(),
                            std::numeric_limits<float>::infinity(),
                            -std::numeric_limits<float>::infinity()}) {
                m.vc_inputs.setValue(1, VL80s::cock_ids[i], v);
                m.applyAnglecockControls();
                check(m.cocks[i].target);
            }
            m.vc_inputs.setValue(1, VL80s::cock_ids[i], float(m.hoses[i].linked));
            m.applyAnglecockControls();
        }
        // Любой двойной ID не меняет уже установленную команду.
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) {
            m.vc_inputs.addInput(0, VL80s::cock_ids[i], vehicle_control_signal_t{});
            m.vc_inputs.setValue(1, VL80s::cock_ids[i], float(!m.hoses[i].linked));
            m.applyAnglecockControls();
            check(m.cocks[i].target == m.hoses[i].linked);
        }
        m.native_controls_ready = false;
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) {
            m.vc_inputs.setValue(1, VL80s::cock_ids[i], float(!m.hoses[i].linked));
        }
        m.applyAnglecockControls();
        for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) check(m.cocks[i].target == m.hoses[i].linked);
    }
    // Отсутствующий ID не превращается в команду закрытия.
    VL80s missing;
    missing.vc_inputs.setCabinesNumber(2);
    for (auto &cock : missing.cocks) cock.open();
    missing.applyAnglecockControls();
    for (auto &cock : missing.cocks) check(cock.target);
    // Legacy startup: механические команды есть, публикации COMMON нет.
    VL80s legacy;
    legacy.native_controls_ready = false;
    legacy.vc_inputs.setCabinesNumber(2);
    for (int id : common_ids) legacy.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
    for (auto &hose : legacy.hoses) hose.linked = true;
    legacy.initAnglecocks();
    for (unsigned i = 0; i < VL80s::cock_ids.size(); ++i) {
        check(legacy.cocks[i].target && legacy.hoses[i].connected);
        check(legacy.vc_inputs.getValue(1, VL80s::cock_ids[i]) == 0.f);
    }
    std::cout << "PASS: " << checks << " anglecock assertions, 128 startup combinations\n";
}
void testShutoffs() {
    unsigned checks = 0;
    auto check = [&](bool ok) {
        ++checks;
        if (!ok) throw std::runtime_error("COMMON shutoff command mismatch");
    };
    auto prepare = [](VL80s &m) {
        m.vc_inputs.setCabinesNumber(2);
        for (int id : common_ids) m.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
    };
    // Все комбинации реального положения оборудования: 4 согласованных, 4 конфликтных.
    for (unsigned mask = 0; mask < 8; ++mask) {
        VL80s m;
        prepare(m);
        const bool pant = (mask & 1u) != 0, bp = (mask & 2u) != 0, il = (mask & 4u) != 0;
        m.pant.target = pant;
        m.ad_bp.target = bp;
        m.ad_il.target = il;
        // Противоположные заглушки XML позволяют отличить публикацию от чтения XML.
        m.vc_inputs.setValue(1, 190, float(!pant));
        m.vc_inputs.setValue(1, 191, float(!bp));
        bool threw = false;
        try { m.initShutoffControls(); }
        catch (const std::runtime_error &err) {
            threw = true;
            const std::string msg = err.what();
            check(msg.find("COMMON 191 startup mismatch") != std::string::npos);
            check(msg.find(bp ? "AD-BP open, AD-IL closed" : "AD-BP closed, AD-IL open") != std::string::npos);
        }
        check(threw == (bp != il));
        check(m.pant.target == pant && m.ad_bp.target == bp && m.ad_il.target == il);
        check(m.pant.commands == 0 && m.ad_bp.commands == 0 && m.ad_il.commands == 0);
        if (threw) {
            check(m.vc_inputs.getValue(1, 190) == float(!pant));
            check(m.vc_inputs.getValue(1, 191) == float(!bp));
            continue;
        }
        check(m.vc_inputs.getValue(1, 190) == float(pant));
        check(m.vc_inputs.getValue(1, 191) == float(bp));
        m.applyShutoffControls();
        check(m.pant.target == pant && m.ad_bp.target == bp && m.ad_il.target == il);
        for (float v : {0.f, .5f, .51f, 1.f, -1.f}) {
            m.vc_inputs.setValue(1, 190, v);
            m.applyShutoffControls();
            check(m.pant.target == (v > .5f) && m.ad_bp.target == bp && m.ad_il.target == il);
        }
        for (float v : {0.f, .5f, .51f, 1.f}) {
            m.vc_inputs.setValue(1, 191, v);
            m.applyShutoffControls();
            check(!m.pant.target && m.ad_bp.target == (v > .5f) && m.ad_il.target == (v > .5f));
        }
    }
    // Для недостоверного 191 сохраняются даже разные предыдущие состояния.
    for (int id : {190, 191}) {
        for (int mode = 0; mode < 7; ++mode) {
            VL80s m;
            m.vc_inputs.setCabinesNumber(mode == 5 ? 3 : 2);
            if (mode != 0) m.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
            if (mode == 1) m.vc_inputs.addInput(0, id, vehicle_control_signal_t{});
            if (mode >= 1) m.vc_inputs.setValue(1, id,
                mode == 2 ? std::numeric_limits<float>::quiet_NaN() :
                mode == 3 ? std::numeric_limits<float>::infinity() :
                mode == 4 ? -std::numeric_limits<float>::infinity() : 1.f);
            m.native_controls_ready = mode != 6;
            m.pant.target = false;
            m.ad_bp.target = false;
            m.ad_il.target = true;
            m.applyShutoffControls();
            check(!m.pant.target && !m.ad_bp.target && m.ad_il.target);
            check(m.pant.commands == 0 && m.ad_bp.commands == 0 && m.ad_il.commands == 0);
        }
    }
    // При валидной команде 191 оба крана получают её даже после ручного рассогласования.
    VL80s m;
    prepare(m);
    m.ad_bp.target = true;
    m.ad_il.target = false;
    m.vc_inputs.setValue(1, 191, 1.f);
    m.applyShutoffControls();
    check(m.ad_bp.target && m.ad_il.target && m.ad_bp.commands == 1 && m.ad_il.commands == 1);
    std::cout << "PASS: " << checks << " shutoff assertions, 8 startup combinations\n";
}
void testOperatingRods() {
    unsigned checks = 0;
    auto check = [&](bool ok) {
        ++checks;
        if (!ok) throw std::runtime_error("COMMON operating rod mismatch");
    };
    auto prepare = [](VL80s &m) {
        m.vc_inputs.setCabinesNumber(2);
        for (int id : common_ids) m.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
    };
    VL80s m;
    prepare(m);
    // Даже если XML/контейнер содержал крайние команды, запуск публикует отпускание.
    m.vc_inputs.setValue(1, 164, 0.f);
    m.vc_inputs.setValue(1, 165, 2.f);
    m.initOperatingRodControls();
    check(m.vc_inputs.getValue(1, 164) == 1.f && m.vc_inputs.getValue(1, 165) == 1.f);
    check(m.rod_fwd.command == -99 && m.rod_bwd.command == -99);
    m.cfwd.force = 345;
    m.cbwd.force = -678;
    m.rod_fwd.output = -.25; // arbitrary simulated actuator output
    m.rod_bwd.output = -.75;
    for (int fwd = 0; fwd <= 2; ++fwd) {
        for (int bwd = 0; bwd <= 2; ++bwd) {
            m.vc_inputs.setValue(1, 164, float(fwd));
            m.vc_inputs.setValue(1, 165, float(bwd));
            m.F_fwd = 10; m.F_bwd = 20;
            m.stepCouplings(1, .01);
            check(m.rod_fwd.command == fwd && m.rod_bwd.command == bwd);
            check(m.rod_fwd.force == 345 && m.rod_bwd.force == -678);
            check(m.cfwd.state == -.25 && m.cbwd.state == -.75);
            check(m.cfwd.stepped && m.cbwd.stepped);
            check(m.F_fwd == 355 && m.F_bwd == -658);
        }
    }
    // Удержание не преобразуется в одиночный импульс; отпускание передаётся.
    for (int c : {2, 2, 2, 1, 0, 0, 1}) {
        m.vc_inputs.setValue(1, 164, float(c));
        m.stepCouplings(2, .01);
        check(m.rod_fwd.command == c);
    }
    for (int id : {164, 165}) {
        const int other = id == 164 ? 165 : 164;
        for (float v : {-1.f, .49f, .5f, 1.5f, 2.01f, 3.f,
                        std::numeric_limits<float>::max(),
                        std::numeric_limits<float>::quiet_NaN(),
                        std::numeric_limits<float>::infinity(),
                        -std::numeric_limits<float>::infinity()}) {
            m.vc_inputs.setValue(1, id, v);
            m.vc_inputs.setValue(1, other, 2.f);
            m.stepCouplings(3, .01);
            check(m.operatingRodCommand(id) == 1 && m.operatingRodCommand(other) == 2);
            check((id == 164 ? m.rod_fwd : m.rod_bwd).command == 1);
        }
        // Конфликт слотов: только затронутый рычаг отпускается.
        VL80s duplicate;
        prepare(duplicate);
        duplicate.vc_inputs.addInput(0, id, vehicle_control_signal_t{});
        duplicate.vc_inputs.setValue(1, id, 2.f);
        duplicate.vc_inputs.setValue(1, other, 2.f);
        duplicate.stepCouplings(3, .01);
        check(duplicate.operatingRodCommand(id) == 1 && duplicate.operatingRodCommand(other) == 2);
        VL80s missing;
        missing.vc_inputs.setCabinesNumber(2);
        missing.vc_inputs.addInput(1, other, vehicle_control_signal_t{});
        missing.vc_inputs.setValue(1, other, 2.f);
        missing.stepCouplings(3, .01);
        check(missing.operatingRodCommand(id) == 1 && missing.operatingRodCommand(other) == 2);
    }
    m.native_controls_ready = false;
    m.stepCouplings(4, .01);
    check(m.rod_fwd.command == 1 && m.rod_bwd.command == 1);
    m.native_controls_ready = true;
    m.vc_inputs.setCabinesNumber(3);
    m.stepCouplings(4, .01);
    check(m.rod_fwd.command == 1 && m.rod_bwd.command == 1);
    std::cout << "PASS: " << checks << " operating rod assertions, 9 command combinations\n";
}
void testHoses() {
    constexpr std::array<int, 7> ids = {149, 150, 151, 152, 153, 154, 189};
    unsigned checks = 0;
    auto check = [&](bool ok) {
        ++checks;
        if (!ok) throw std::runtime_error("COMMON hose command mismatch");
    };
    auto prepare = [&](VL80s &m) {
        m.vc_inputs.setCabinesNumber(2);
        for (int id : common_ids) m.vc_inputs.addInput(1, id, vehicle_control_signal_t{});
    };
    auto tick = [&](VL80s &m) {
        for (unsigned i = 0; i < ids.size(); ++i) {
            m.applyHoseControl(ids[i], &m.hoses[i]);
            m.hoses[i].step(1, .01);
        }
    };
    // Все варианты начальной связности; публикация нейтрали не соединяет
    // и не разъединяет ни одного рукава, не меняет ни одного крана.
    for (unsigned mask = 0; mask < (1u << ids.size()); ++mask) {
        VL80s m;
        prepare(m);
        for (unsigned i = 0; i < ids.size(); ++i) {
            m.hoses[i].linked = (mask & (1u << i)) != 0;
            m.vc_inputs.setValue(1, ids[i], i % 2 ? 0.f : 2.f);
        }
        m.initAnglecocks();
        m.initHoseControls();
        for (unsigned i = 0; i < ids.size(); ++i) {
            check(m.vc_inputs.getValue(1, ids[i]) == 1.f);
            check(m.hoses[i].command == -99);
        }
        tick(m);
        for (unsigned i = 0; i < ids.size(); ++i) {
            check(m.hoses[i].command == 1);
            check(m.hoses[i].linked == ((mask & (1u << i)) != 0));
            check(m.hoses[i].connected == m.hoses[i].linked);
            check(m.cocks[i].target == m.hoses[i].linked);
        }
    }
    VL80s m;
    prepare(m);
    m.initHoseControls();
    for (unsigned i = 0; i < ids.size(); ++i) {
        // Удержание, отпускание, повторное нажатие: без собственного latch.
        for (int c : {2, 2, 1, 0, 0, 1, 2, 1}) {
            m.vc_inputs.setValue(1, ids[i], float(c));
            tick(m);
            for (unsigned j = 0; j < ids.size(); ++j)
                check(m.hoses[j].command == (i == j ? c : 1));
        }
        for (float v : {-1.f, .5f, 1.5f, 2.01f, 3.f,
                        std::numeric_limits<float>::max(),
                        std::numeric_limits<float>::quiet_NaN(),
                        std::numeric_limits<float>::infinity(),
                        -std::numeric_limits<float>::infinity()}) {
            m.vc_inputs.setValue(1, ids[i], v);
            tick(m);
            check(m.hoses[i].command == 1);
        }
        m.vc_inputs.setValue(1, ids[i], 1.f);
        VL80s duplicate;
        prepare(duplicate);
        duplicate.initHoseControls();
        duplicate.vc_inputs.addInput(0, ids[i], vehicle_control_signal_t{});
        duplicate.vc_inputs.setValue(1, ids[i], 2.f);
        const unsigned other = (i + 1) % ids.size();
        duplicate.vc_inputs.setValue(1, ids[other], 2.f);
        tick(duplicate);
        check(duplicate.hoses[i].command == 1 && duplicate.hoses[other].command == 2);
        VL80s missing;
        missing.vc_inputs.setCabinesNumber(2);
        missing.vc_inputs.addInput(1, ids[other], vehicle_control_signal_t{});
        missing.vc_inputs.setValue(1, ids[other], 2.f);
        tick(missing);
        check(missing.hoses[i].command == 1 && missing.hoses[other].command == 2);
    }
    for (int id : ids) m.vc_inputs.setValue(1, id, 2.f);
    m.native_controls_ready = false;
    tick(m);
    for (const auto &hose : m.hoses) check(hose.command == 1);
    m.native_controls_ready = true;
    m.vc_inputs.setCabinesNumber(3);
    tick(m);
    for (const auto &hose : m.hoses) check(hose.command == 1);
    std::cout << "PASS: " << checks << " hose assertions, 128 startup combinations\n";
}

void testSMECommands() {
    unsigned checks = 0;
    auto check = [&](bool ok) {
        ++checks;
        if (!ok) throw std::runtime_error("SME native command mismatch");
    };
    VL80s m;
    m.vc_inputs.setCabinesNumber(2);
    for (int id : {192,193}) m.vc_inputs.addInput(1,id,vehicle_control_signal_t{});
    auto tick = [&](float f, float b, double ef, double eb) {
        m.vc_inputs.setValue(1,192,f);
        m.vc_inputs.setValue(1,193,b);
        m.stepSMETest(0,.01);
        check(m.front.output_signals[SME_OUTPUT_REF_STATE] == ef);
        check(m.rear.output_signals[SME_OUTPUT_REF_STATE] == eb);
        check(!m.front.legacy && !m.rear.legacy);
        check(!m.front.isConnected() && !m.rear.isConnected());
    };
    for (int f : {0,1,2}) for (int b : {0,1,2}) {
        tick(f,b,f-1,b-1);
        tick(f,b,f-1,b-1);
        tick(1,1,0,0);
    }
    for (float v : {-1.f,.5f,1.5f,3.f,std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()}) {
        tick(v,2,0,1);
        tick(0,v,-1,0);
    }
    m.vc_inputs.addInput(0,192,vehicle_control_signal_t{});
    tick(2,2,0,1);
    m.native_controls_ready = false;
    tick(2,0,0,0);
    m.native_controls_ready = true;
    m.vc_inputs.setCabinesNumber(3);
    m.stepSMETest(0,.01);
    check(m.front.output_signals[0] == 0 && m.rear.output_signals[0] == 0);
    m.front.is_linked = true;
    m.front.input_signals[SME_INPUT_IS_CONNECTED] = 1;
    check(m.front.isConnected() && !m.rear.isConnected());
    std::cout << "PASS: " << checks << " SME connector assertions, 9 command combinations\n";
}

void testKM84Inhibit() {
    unsigned checks = 0;
    auto check = [&](bool ok) {
        ++checks;
        if (!ok) throw std::runtime_error("KM84 early SME inhibit mismatch");
    };
    for (int mask = 0; mask < 4; ++mask) {
        VL80s m;
        m.vc_inputs.setCabinesNumber(2);
        for (int id : {124,128,129,168})
            m.vc_inputs.addInput(0,id,vehicle_control_signal_t{});
        m.vc_inputs.setValue(0,124,1.f);
        m.vc_inputs.setValue(0,128,2.f);
        m.vc_inputs.setValue(0,129,3.f);
        m.vc_inputs.setValue(0,168,.5f);
        m.front.is_linked = m.rear.is_linked = true;
        m.front.input_signals[SME_NO_REVERS_HANDLE] = mask & 1 ? 1 : 0;
        m.rear.input_signals[SME_NO_REVERS_HANDLE] = mask & 2 ? 1 : 0;
        m.km_boundary.inserted = true;
        for (int tick = 0; tick < 3; ++tick) {
            m.stepKM84Test();
            check(m.km_boundary.inserted == (mask == 0));
            check(m.km_boundary.insert_requests == (mask == 0 ? unsigned(tick+1) : 0u));
            check(m.km_boundary.revers == (mask == 0 ? 2 : 1));
            check(m.km_boundary.main == (mask == 0 ? 3 : 1));
            check(m.km_boundary.brake == (mask == 0 ? .5 : 0));
        }
    }
    std::cout << "PASS: " << checks << " KM84 inhibit assertions\\n";
}
int main() {
    testKM84Inhibit();
    testSMECommands();
    testHoses();
    testOperatingRods();
    testShutoffs();
    testAnglecocks();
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