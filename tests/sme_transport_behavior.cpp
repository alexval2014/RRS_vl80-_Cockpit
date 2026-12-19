#include "vl80-sme-transport.h"
#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

using namespace vl80_sme;

namespace {
int checks = 0;
void check(bool ok, const char *what)
{
    ++checks;
    if (!ok) { std::cerr << "FAIL: " << what << '\n'; std::exit(1); }
}
struct Endpoint {
    std::array<double, NUM_VL80_SME_SIGNALS> in{}, out{};
    bool isConnected() const { return in[SME_INPUT_IS_CONNECTED] == 1.0; }
    double getSignal(int id) const { return in[id]; }
    double getOutputSignal(int id) const { return out[id]; }
    void setInputSignal(int id, double value) { in[id] = value; }
    void setSignal(int id, double value) { out[id] = value; }
};
struct Section {
    Endpoint port[2];
    bool revers = false;
    Route route = Route::None;
};

void exchange(Endpoint &a, Endpoint &b, bool connected)
{
    a.in[0] = b.in[0] = connected ? 1.0 : 0.0;
    if (connected) exchangeSymmetric(a, b);
    else clearDisconnected(a, b);
}

// Синхронная модель линейной цепочки, не планировщик Vehicle RRS.
// Использует те же функции маршрутизации и обмена, что и производственный код.
void tick(std::vector<Section> &sections, const std::vector<bool> &links)
{
    for (auto &s : sections)
    {
        auto &f = s.port[0]; auto &b = s.port[1];
        s.route = commandRoute(s.revers, f, b, SME_TRACTION_CMD_TTL, 4);
        double ttl = s.route == Route::Local ? 4 :
            s.route == Route::Forward ? f.in[SME_TRACTION_CMD_TTL] - 1 :
            s.route == Route::Backward ? b.in[SME_TRACTION_CMD_TTL] - 1 : 0;
        f.out[SME_NUM_SECTIONS] = connectedSignal(b, SME_NUM_SECTIONS) + 1;
        b.out[SME_NUM_SECTIONS] = connectedSignal(f, SME_NUM_SECTIONS) + 1;
        f.out[SME_NO_REVERS_HANDLE] = s.revers ? 1 : connectedSignal(b, SME_NO_REVERS_HANDLE);
        b.out[SME_NO_REVERS_HANDLE] = s.revers ? 1 : connectedSignal(f, SME_NO_REVERS_HANDLE);
        for (int k = 0; k < 2; ++k)
        {
            auto &dst = s.port[k];
            clearCommand(dst, SME_TRACTION_CMD_TTL, SME_TRACTION_GV_RETURN);
            if (sendTo(s.route, k == 0, ttl)) {
                dst.out[SME_TRACTION_CMD_TTL] = ttl;
                dst.out[SME_TRACTION_ENABLE] = 1;
            }
        }
    }
    for (std::size_t i = 0; i < links.size(); ++i)
        exchange(sections[i].port[1], sections[i+1].port[0], links[i]);
}
}

int main()
{
    Endpoint a, b;
    for (int id = 0; id < NUM_VL80_SME_SIGNALS; ++id) {
        a.out[id] = 100 + id; b.out[id] = 200 + id;
        a.in[id] = b.in[id] = -1;
    }
    exchangeSymmetric(a, b);
    std::array<bool, NUM_VL80_SME_SIGNALS> expected{};
    expected[SME_NUM_SECTIONS] = expected[SME_NO_REVERS_HANDLE] = true;
    for (int id = SME_TRACTION_CMD_TTL; id <= SME_RT_ACK_SESSION; ++id)
        expected[id] = true;
    for (int id = 0; id < NUM_VL80_SME_SIGNALS; ++id) {
        check(a.in[id] == (expected[id] ? b.out[id] : -1), "forward mapping");
        check(b.in[id] == (expected[id] ? a.out[id] : -1), "backward mapping");
    }
    // Explicitly check new RT session fields and unchanged signal indices.
    static_assert(SME_RT_ACK_SESSION < NUM_VL80_SME_SIGNALS);
    a.out[SME_RT_SESSION] = 42;
    b.out[SME_RT_PAIR_ACK] = 1;
    b.out[SME_RT_ACK_SESSION] = 41;
    exchange(a, b, true);
    check(b.in[SME_RT_SESSION] == 42, "RT session transport");
    check(a.in[SME_RT_PAIR_ACK] == 1, "RT acknowledgement transport");
    check(a.in[SME_RT_ACK_SESSION] == 41, "RT old session transport");
    b.out[SME_RT_ACK_SESSION] = 42;
    exchange(a, b, true);
    check(a.in[SME_RT_ACK_SESSION] == 42, "RT new session transport");
    exchange(a, b, false);
    for (int id = 0; id < NUM_VL80_SME_SIGNALS; ++id)
        check(a.in[id] == 0 && b.in[id] == 0, "disconnect clear");

    for (int f = 0; f <= 5; ++f)
        for (int bwd = 0; bwd <= 5; ++bwd)
            check(sectionCountAllowed(f, bwd) == (f < 4 && bwd < 4 && f+bwd <= 4), "section limit");
    check(!sectionCountAllowed(1.5, 1), "fractional count");
    check(!sectionCountAllowed(-1, 1), "negative count");
    check(!sectionCountAllowed(std::numeric_limits<double>::quiet_NaN(), 1), "NaN count");
    check(!validTtl(1.5, 4) && !validTtl(5, 4) && !validTtl(0, 4), "invalid TTL");
    check(!validTtl(std::numeric_limits<double>::infinity(), 4), "infinite TTL");

    for (int r = 0; r <= 1; ++r)
        for (int f = 0; f <= 1; ++f)
            for (int bwd = 0; bwd <= 1; ++bwd)
                for (int ft = 0; ft <= 1; ++ft)
                    for (int bt = 0; bt <= 1; ++bt) {
                        auto got = selectRoute(r, f, bwd, ft, bt, 4);
                        Route want = Route::None;
                        if (r && !(f || bwd || ft || bt)) want = Route::Local;
                        if (!r && f && ft && !bwd && !bt) want = Route::Forward;
                        if (!r && bwd && bt && !f && !ft) want = Route::Backward;
                        check(got == want, "ownership table");
                    }
    a.in[SME_NO_REVERS_HANDLE] = a.in[SME_TRACTION_CMD_TTL] = 1;
    check(commandRoute(false, a, b, SME_TRACTION_CMD_TTL, 4) == Route::None, "ignore disconnected stale input");
    check(!sendTo(Route::Forward, true, 3) && sendTo(Route::Forward, false, 3), "no echo forward");
    check(!sendTo(Route::Backward, false, 3) && sendTo(Route::Backward, true, 3), "no echo backward");
    check(!sendTo(Route::Backward, true, 0), "last hop not forwarded");
    check(selectRoute(false, true, false, 1, 0, 1) == Route::Forward, "RT one hop accepted");
    check(selectRoute(false, true, false, 2, 0, 1) == Route::None, "RT cannot propagate twice");

    // Любая ведущая позиция, от одной до четырёх секций.
    for (int n = 1; n <= 4; ++n)
        for (int leader = 0; leader < n; ++leader) {
            std::vector<Section> sections(n);
            std::vector<bool> links(n-1, true);
            sections[leader].revers = true;
            for (int k = 0; k < 12; ++k) tick(sections, links);
            for (int i = 0; i < n; ++i) {
                check(sections[i].route == (i == leader ? Route::Local :
                    i < leader ? Route::Backward : Route::Forward), "linear consist route");
                check(sections[i].port[0].out[SME_NUM_SECTIONS] == n-i, "forward section count");
                check(sections[i].port[1].out[SME_NUM_SECTIONS] == i+1, "backward section count");
                if (i != leader) {
                    int src = i < leader ? 1 : 0;
                    check(sections[i].port[src].out[SME_TRACTION_CMD_TTL] == 0, "no packet reflection");
                }
            }
            if (n > 1) {
                links[0] = false;
                for (int k = 0; k < 8; ++k) tick(sections, links);
                for (int i = 0; i < n; ++i)
                    if ((i == 0) != (leader == 0))
                        check(sections[i].route == Route::None, "detached group no stale permission");
                links[0] = true;
                for (int k = 0; k < 12; ++k) tick(sections, links);
                for (int i = 0; i < n; ++i)
                    check(sections[i].route == (i == leader ? Route::Local :
                          i < leader ? Route::Backward : Route::Forward), "reconnected route");
                sections[leader].revers = false;
                for (int k = 0; k < 8; ++k) tick(sections, links);
                for (auto &s : sections) check(s.route == Route::None, "old owner removed");
            }
        }
    std::vector<Section> conflict(4);
    conflict.front().revers = conflict.back().revers = true;
    for (int k = 0; k < 12; ++k) tick(conflict, {true,true,true});
    for (auto &s : conflict) check(s.route == Route::None, "two masters blocked after propagation");
    std::cout << "SME transport PASS: " << checks << " checks\n";
}
