#ifndef VL80_SME_TRANSPORT_H
#define VL80_SME_TRANSPORT_H

#include "vl80-sme-signals.h"
#include <cmath>

namespace vl80_sme
{
// Только симметричные поля. Цепи E*_IN/OUT имеют отдельные соответствия
// в JointVL80sme; не включать их в этот перечень.
inline constexpr int symmetric_signals[] = {
    SME_NUM_SECTIONS, SME_NO_REVERS_HANDLE,
    SME_TRACTION_CMD_TTL, SME_TRACTION_MAIN_POS, SME_TRACTION_REVERS_POS,
    SME_TRACTION_ENABLE, SME_TRACTION_GV_STATE, SME_TRACTION_GV_RETURN,
    SME_AUX_CMD_TTL, SME_AUX_MASTER, SME_AUX_PHASE_START, SME_AUX_COMPRESSOR,
    SME_AUX_FAN1, SME_AUX_FAN2, SME_AUX_FAN3, SME_AUX_FAN4, SME_AUX_LOW_OIL_TEMP,
    SME_BRAKE_CMD_TTL, SME_BRAKE_POSITION, SME_BRAKE_T_LEVEL,
    SME_BRAKE_FORCE_SELECTOR, SME_BRAKE_FIELD_CURRENT, SME_BRAKE_VUV_CONTROL,
    SME_BRAKE_EXCITATION_CONTACTORS, SME_BRAKE_LOW_SPEED_SHUNT,
    SME_BRAKE_FEEDBACK_FORCE_N, SME_BRAKE_FEEDBACK_MAX_IA,
    SME_BRAKE_FEEDBACK_PROTECTION_TRIP, SME_RT_PAIR_PORT, SME_RT_PAIR_ACK,
    SME_RT_SESSION, SME_RT_ACK_SESSION
};

template<class Endpoint>
void exchangeSymmetric(Endpoint &fwd, Endpoint &bwd)
{
    for (int id : symmetric_signals)
    {
        fwd.setInputSignal(id, bwd.getOutputSignal(id));
        bwd.setInputSignal(id, fwd.getOutputSignal(id));
    }
}

template<class Endpoint>
void clearDisconnected(Endpoint &fwd, Endpoint &bwd)
{
    for (int id = SME_NUM_SECTIONS; id < NUM_VL80_SME_SIGNALS; ++id)
    {
        fwd.setInputSignal(id, 0.0);
        bwd.setInputSignal(id, 0.0);
    }
}

// На запуске счётчики могут быть нулевыми до первого шага секций.
// После распространения счётчиков сумма двух частей не должна превышать 4.
inline bool sectionCountAllowed(double fwd, double bwd)
{
    return fwd >= 0.0 && bwd >= 0.0 && fwd < 4.0 && bwd < 4.0 &&
           std::floor(fwd) == fwd && std::floor(bwd) == bwd && fwd + bwd <= 4.0;
}

enum class Route { None, Local, Forward, Backward };

inline bool validTtl(double ttl, double max_ttl)
{
    return ttl >= 1.0 && ttl <= max_ttl && std::floor(ttl) == ttl;
}

// Входящий запрет реверса и пакет должны приходить с одной стороны.
// Любой наблюдаемый конфликт источников блокирует пакет, а не выбирает
// случайного победителя по TTL. TTL — число переходов, не таймер.
inline Route selectRoute(bool revers, bool fwd_inhibit, bool bwd_inhibit,
                         double fwd_ttl, double bwd_ttl, double max_ttl)
{
    const bool fwd_valid = validTtl(fwd_ttl, max_ttl);
    const bool bwd_valid = validTtl(bwd_ttl, max_ttl);
    if (revers)
        return (!fwd_inhibit && !bwd_inhibit && !fwd_valid && !bwd_valid)
            ? Route::Local : Route::None;
    if (fwd_inhibit && !bwd_inhibit && fwd_valid && !bwd_valid)
        return Route::Forward;
    if (bwd_inhibit && !fwd_inhibit && bwd_valid && !fwd_valid)
        return Route::Backward;
    return Route::None;
}

template<class Endpoint>
double connectedSignal(const Endpoint &ep, int id)
{
    return ep.isConnected() ? ep.getSignal(id) : 0.0;
}

template<class Endpoint>
Route commandRoute(bool revers, const Endpoint &fwd, const Endpoint &bwd,
                   int ttl_id, double max_ttl)
{
    return selectRoute(revers,
        connectedSignal(fwd, SME_NO_REVERS_HANDLE) == 1.0,
        connectedSignal(bwd, SME_NO_REVERS_HANDLE) == 1.0,
        connectedSignal(fwd, ttl_id), connectedSignal(bwd, ttl_id), max_ttl);
}

// Не отражаем принятый пакет обратно в сторону источника.
// Последний получатель применяет команду локально, но при TTL=0
// не публикует её дальше.
inline bool sendTo(Route route, bool destination_is_forward, double ttl)
{
    return ttl >= 1.0 && (route == Route::Local ||
        (route == Route::Forward && !destination_is_forward) ||
        (route == Route::Backward && destination_is_forward));
}

template<class Endpoint>
void clearCommand(Endpoint &ep, int first, int last)
{
    for (int id = first; id <= last; ++id)
        ep.setSignal(id, 0.0);
}
} // namespace vl80_sme

#endif // VL80_SME_TRANSPORT_H
