// R4: выполняются фрагменты действующих C++-исходников, а не их Python-перевод.
// Ограничение: это изолированная проверка условий, не экземпляр Vehicle/RRS.
#include <vl80-controls.h>
#include <array>
#include <cmath>
#include <map>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "profile_inputs.inc"

namespace {
int checks = 0;
void check(bool condition, const std::string &message)
{
    ++checks;
    // Не используем assert: проверки работают также в Release с NDEBUG.
    if (!condition) throw std::runtime_error(message);
}

// Заменяем только интерфейс .contains(); семантика наличия ключа соответствует
// используемому QMap. Qt, оборудование и initClientInputSignal здесь не запускаются.
struct InputMap {
    std::set<int> ids;
    std::map<int, float> values;
    bool contains(int id) const { return ids.count(id) != 0; }
};
struct InputContainer : std::vector<InputMap> {
    bool contains(std::size_t cab, int id) const {
        return cab < size() && (*this)[cab].contains(id);
    }
    float getValue(std::size_t cab, int id) const {
        const auto &values = at(cab).values;
        auto it = values.find(id);
        return it == values.end() ? 0.f : it->second;
    }
};
struct NativeHarness {
    static constexpr int CAB1 = actual_cab_index;
    static constexpr int COMMON = 1;
    int native_control_schema = 615;
    bool native_controls_ready = true; // Проверяем сброс ранее выставленного флага.
    bool reached_hardware = false;
    InputContainer vc_inputs;
    void validate()
    {
#include "native_guard.inc"
        reached_hardware = true;
    }
};

NativeHarness makeNative(const std::set<int> &ids, int count = 2)
{
    NativeHarness model;
    model.vc_inputs.resize(static_cast<std::size_t>(count));
    if (count > 0) model.vc_inputs[0].ids = ids;
    if (count > 1) model.vc_inputs[1].ids = common_ids;
    return model;
}

void checkRejected(NativeHarness &model, const std::string &label)
{
    bool threw = false;
    try { model.validate(); }
    catch (const std::runtime_error &) { threw = true; }
    check(threw, label + ": should throw");
    check(!model.reached_hardware, label + ": hardware must not be enabled");
    check(!model.native_controls_ready, label + ": ready must be reset");
}

struct Contactor {
    bool closed = false;
    bool getState() const { return closed; }
};
struct Protection {
    std::array<bool, 4> tripped{};
    bool isRPTrip(int index) const { return tripped.at(static_cast<std::size_t>(index)); }
};

float actualTdLamp(unsigned closed_mask, unsigned trip_mask)
{
    std::array<Contactor, 4> contactors{};
    std::array<Contactor *, 4> line_contactor{};
    Protection protection;
    auto *traction_protection = &protection;
    for (unsigned i = 0; i < 4; ++i) {
        contactors[i].closed = (closed_mask & (1u << i)) != 0;
        line_contactor[i] = &contactors[i];
        protection.tripped[i] = (trip_mask & (1u << i)) != 0;
    }
    constexpr int SIG_LIGHT_TD = 0;
    float analogSignal[1] = {-99.0f}; // Доказываем, что значение действительно записано.
#include "td_lamp.inc"
    return analogSignal[SIG_LIGHT_TD];
}

void testNative()
{
    check(actual_cab_index == 0, "CAB1 must address slot zero");
    check(CTRL_BRAKE_FORCE_SELECTOR == 187, "brake force ControlID");
    for (const auto *ids : {&active_ids, &inactive_ids}) {
        auto good = makeNative(*ids);
        good.validate();
        check(good.reached_hardware, "schema 615 with two slots must pass preflight");
        check(!good.native_controls_ready, "ready is set only after hardware initialization");
        check(ids->size() == 60 && ids->count(187) == 1 &&
              ids->count(133) == 1 && ids->count(134) == 1 && ids->count(135) == 1,
              "all 60 profile IDs including 133/134/135 and 187");
        for (int id : common_ids) {
            auto missing = makeNative(*ids);
            missing.vc_inputs[1].ids.erase(id);
            checkRejected(missing, "missing COMMON " + std::to_string(id));
            auto duplicate = makeNative(*ids);
            duplicate.vc_inputs[0].ids.insert(id);
            checkRejected(duplicate, "duplicate COMMON in CAB1");
            auto badValue = makeNative(*ids);
            badValue.vc_inputs[1].values[id] = std::nanf("");
            checkRejected(badValue, "nonfinite COMMON");
        }
        auto duplicateCab = makeNative(*ids);
        duplicateCab.vc_inputs[1].ids.insert(187);
        checkRejected(duplicateCab, "duplicate CAB1 in COMMON");
        // Каждый отсутствующий обязательный вход должен прервать инициализацию.
        for (int id : *ids) {
            auto missing = makeNative(*ids);
            missing.vc_inputs[0].ids.erase(id);
            checkRejected(missing, "missing ControlID " + std::to_string(id));
        }
        for (int count : {0, 1, 3}) {
            auto bad = makeNative(*ids, count);
            checkRejected(bad, "wrong slot count " + std::to_string(count));
        }
        for (int schema : {-1, 614, 616}) {
            auto bad = makeNative(*ids);
            bad.native_control_schema = schema;
            checkRejected(bad, "wrong schema");
        }
        auto commonOnly = makeNative({});
        commonOnly.vc_inputs[1].ids = *ids;
        checkRejected(commonOnly, "common slot cannot replace first-cab controls");
        auto missing187 = makeNative(*ids);
        missing187.vc_inputs[0].ids.erase(187);
        missing187.vc_inputs[1].ids.insert(187);
        checkRejected(missing187, "187 in common slot is insufficient");
        for (int count : {0, 1, 2, 3}) {
            auto legacy = makeNative({}, count);
            legacy.native_control_schema = 0;
            legacy.validate();
            check(!legacy.reached_hardware && !legacy.native_controls_ready,
                  "legacy schema returns without activating native controls");
        }
    }
}

void testTd()
{
    // Полная таблица истинности 4 ЛК + 4 РП: ровно 256 комбинаций.
    // Независимый критерий: единственное состояние «погашена» — 1111/0000.
    for (unsigned lk = 0; lk < 16; ++lk)
        for (unsigned rp = 0; rp < 16; ++rp)
            check(actualTdLamp(lk, rp) == ((lk == 15 && rp == 0) ? 0.0f : 1.0f),
                  "TD mismatch LK=" + std::to_string(lk) + " RP=" + std::to_string(rp));
    // Последовательность повторных вычислений: размыкание, замыкание при
    // сохранённой защите, затем сброс защиты. Это не модель реле/его защёлки.
    check(actualTdLamp(0, 0) == 1.0f, "open contactors");
    check(actualTdLamp(15, 8) == 1.0f, "RP4 remains active after closure");
    check(actualTdLamp(15, 0) == 0.0f, "reset protection with all contactors closed");
}
} // namespace

int main()
{
    try {
        testNative();
        testTd();
        std::cout << "PASS: " << checks
                  << " C++ assertions; 256 TD combinations; native preflight for both profiles\n";
        std::cout << "LIMIT: extracted production fragments with test doubles; full Vehicle NOT RUN\n";
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
