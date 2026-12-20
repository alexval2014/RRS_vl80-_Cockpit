#include "vl80-rt-substitution-request.h"
#include "vl80-brake-latch.h"
#include <array>
#include <cstdlib>
#include <iostream>

int main()
{
    using namespace vl80_brake;
    int checks = 0;
    auto check = [&](bool result, const char *name) {
        ++checks;
        if (!result) {
            std::cerr << "FAIL: " << name << " at check " << checks << '\n';
            std::exit(1);
        }
    };

    // Полная таблица истинности: новая функция обязана воспроизводить
    // прежний код до отдельного изменения алгоритма.
    for (unsigned mask = 0; mask < 128; ++mask) {
        std::array<bool, 7> f{};
        for (unsigned i = 0; i < f.size(); ++i)
            f[i] = (mask & (1u << i)) != 0;
        const bool expected = f[0] || (f[1] &&
            (!f[2] || !f[3] || !f[4] || f[5] || f[6]));
        check(substitutionAfterPowerStep(f[0], f[1], f[2], f[3],
            f[4], f[5], f[6]) == expected, "post-step equivalence");
    }
    for (unsigned mask = 0; mask < 64; ++mask) {
        std::array<bool, 6> f{};
        for (unsigned i = 0; i < f.size(); ++i)
            f[i] = (mask & (1u << i)) != 0;
        bool expected = f[0];
        if (f[1] && f[2] && !f[3]) expected = true;
        if (f[4] && !f[5]) expected = false;
        if (f[5]) expected = true;
        check(substitutionBeforePowerStep(f[0], f[1], f[2], f[3],
            f[4], f[5]) == expected, "pre-step equivalence");
    }

    // Последовательность двух evaluate() с общей рабочей защёлкой.
    // Известные дефекты здесь характеризуют ТЕКУЩЕЕ поведение,
    // а не являются целевыми критериями правильности.
    bool latched = false, armed = false;
    auto evaluate = [&](bool demand, bool request, bool emergency, bool zero,
                        bool bp = true, bool bc = true) {
        updateSubstitutionLatch(demand, request, emergency, zero, bp, bc,
                                latched, armed);
    };
    bool req = substitutionBeforePowerStep(false, true, true, false, false, false);
    evaluate(true, req, false, false);
    check(req && latched, "BI-01 current: startup ACK missing latches");
    req = substitutionAfterPowerStep(false, true, true, true, true, false, false);
    evaluate(true, req, false, false);
    check(!req && latched && !armed, "late ACK cannot release latch under demand");
    req = substitutionBeforePowerStep(req, false, false, true, true, false);
    evaluate(false, req, false, true);
    check(!req && !latched && !armed, "valid zero with restored pressure releases");

    req = substitutionBeforePowerStep(false, true, true, true, false, false);
    evaluate(true, req, false, false);
    check(!req && !latched, "healthy pre-step");
    req = substitutionAfterPowerStep(false, true, true, false, false, false, false);
    evaluate(true, req, false, false);
    check(req && latched, "BI-01 current: delayed excitation latches");

    latched = armed = false;
    req = substitutionAfterPowerStep(false, true, true, true, false, false, false);
    evaluate(true, req, false, false);
    check(req && latched, "missing LK latches");
    latched = armed = false;
    req = substitutionAfterPowerStep(false, true, true, true, true, false, true);
    evaluate(true, req, false, false);
    check(req && latched, "remote protection latches");
    latched = armed = false;
    req = substitutionAfterPowerStep(false, true, true, true, true, true, false);
    evaluate(true, req, false, false);
    check(req && latched, "local protection latches");
    latched = armed = false;
    req = substitutionBeforePowerStep(false, false, false, false, false, true);
    evaluate(true, req, false, false);
    check(req && latched, "lost follower demand latches despite invalid zero");
    req = substitutionAfterPowerStep(true, false, false, false, false, false, false);
    check(req, "lost demand retained post-step");
    req = substitutionBeforePowerStep(req, false, false, false, true, false);
    evaluate(false, req, false, true, true, false);
    check(!req && latched && armed, "explicit zero waits for BC");
    evaluate(false, req, false, true);
    check(!latched && !armed, "restored pressure clears latch");
    evaluate(false, false, true, true);
    check(latched && !armed, "emergency independent of electrical request");
    evaluate(false, false, false, true);
    check(!latched && !armed, "emergency cleared, zero and pressure restored");
    req = substitutionAfterPowerStep(false, false, false, false, false, false, false);
    check(!req, "position P does not request electrical substitution");
    std::cout << "RT substitution characterization PASS: " << checks
              << " checks (known startup defect retained)\n";
}
