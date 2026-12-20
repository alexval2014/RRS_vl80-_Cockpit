#pragma once

// Предикаты запроса замещения РТ. Независимы от Qt/RRS, но используются
// непосредственно в силовом шаге ВЛ80С. Здесь сохранена исходная семантика;
// разделение подготовки и отказа будет отдельным изменением.
namespace vl80_brake
{
inline bool substitutionBeforePowerStep(bool previous_request,
    bool brake_requested, bool service_position, bool pair_permission,
    bool explicit_zero, bool lost_demand)
{
    if (brake_requested && service_position && !pair_permission)
        previous_request = true;
    if (explicit_zero && !lost_demand)
        previous_request = false;
    if (lost_demand)
        previous_request = true;
    return previous_request;
}

inline bool substitutionAfterPowerStep(bool lost_demand,
    bool service_position, bool rt_permission, bool pair_excitation,
    bool all_brake_lk_closed, bool local_trip, bool remote_trip)
{
    return lost_demand || (service_position &&
        (!rt_permission || !pair_excitation || !all_brake_lk_closed ||
         local_trip || remote_trip));
}
}
