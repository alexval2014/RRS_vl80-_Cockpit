#include "vl80s.h"

#include "vl80-burt125.h"
#include "vl80-line-contactor.h"
#include "vl80-sme-connector.h"
#include "vl80-sme-signals.h"
#include "vl80-sme-transport.h"
#include "vl80-vuv60.h"

#include <vl80-controls.h>

#include <algorithm>
#include <cmath>

void VL80s::updateBrakeSME()
{
    constexpr double SOURCE_TTL = 1.0;

    const auto route = vl80_sme::commandRoute(km->isReversHandle(),
        *sme_fwd, *sme_bwd, SME_BRAKE_CMD_TTL, SOURCE_TTL);
    const bool local_master = route == vl80_sme::Route::Local;
    // Rear-to-rear is the proposed simulator pairing convention.
    // Do not infer a pair from the number of connected neighbors.
    VL80SME *pair = sme_bwd->isConnected() &&
        sme_bwd->getSignal(SME_RT_PAIR_PORT) == 1.0 ? sme_bwd : nullptr;
    // Preserve local brake demand even without an eligible pair.

    const bool session_active = local_master && pair;
    if (session_active && !brake_rt_session_active)
    {
        // All 32-bit unsigned values are exactly representable in double.
        if (++brake_rt_session == 0) ++brake_rt_session;
    }
    brake_rt_session_active = session_active;
    brake_rt_ack_valid = session_active &&
        pair->getSignal(SME_RT_PAIR_ACK) == 1.0 &&
        pair->getSignal(SME_RT_ACK_SESSION) == double(brake_rt_session);
    double received_session = 0.0;
    const bool previous_follower_demand = brake_pair_role == 2 &&
        brake_cmd_valid && brake_cmd_position >= BRAKE_POS_PT;

    // Обратная связь ведомой секции приходит с задержкой в один шаг СМЕ.
    brake_remote_force_n = 0.0;
    brake_remote_max_ia = 0.0;
    brake_remote_protection_trip = false;

    for (VL80SME *src : {sme_fwd, sme_bwd})
    {
        if (!local_master || src != pair || !src->isConnected() ||
            !brake_rt_ack_valid)
            continue;

        brake_remote_force_n +=
            std::max(
                0.0,
                src->getSignal(
                    SME_BRAKE_FEEDBACK_FORCE_N));

        brake_remote_max_ia =
            std::max(
                brake_remote_max_ia,
                std::abs(
                    src->getSignal(
                        SME_BRAKE_FEEDBACK_MAX_IA)));

        brake_remote_protection_trip =
            brake_remote_protection_trip ||
            (src->getSignal(
                SME_BRAKE_FEEDBACK_PROTECTION_TRIP) > 0.5);
    }

    if (local_master)
    {
        brake_cmd_valid = true;
        brake_cmd_ttl = SOURCE_TTL;

        brake_force_selector_pos = static_cast<int>(std::lround(std::clamp(
            controlValue(CTRL_BRAKE_FORCE_SELECTOR,
                static_cast<float>(brake_force_selector_pos)), 0.0f, 11.0f)));

        brake_cmd_position =
            km->getBrakePositionIndex();

        brake_cmd_t_level =
            km->getBrakeTLevel();

        brake_cmd_force_selector =
            brake_force_selector_pos;

        brake_cmd_field_current =
            (vuv60 != nullptr)
            ? vuv60->getFieldCurrent()
            : 0.0;

        brake_cmd_vuv_control =
            (burt != nullptr)
            ? burt->getVUVControl()
            : 0.0;

        brake_cmd_excitation_contactors =
            (excitation_contactor[0] != nullptr) &&
            (excitation_contactor[1] != nullptr) &&
            excitation_contactor[0]->getState() &&
            excitation_contactor[1]->getState();

        brake_cmd_low_speed_shunt =
            (burt != nullptr)
            ? burt->isLowSpeedShuntRequested()
            : false;

        brake_pair_role = 1;
    }
    else
    {
        VL80SME *src = route == vl80_sme::Route::Forward ? sme_fwd :
                       route == vl80_sme::Route::Backward ? sme_bwd : nullptr;
        const double ttl = src ? src->getSignal(SME_BRAKE_CMD_TTL) : 0.0;

        const double session = src ? src->getSignal(SME_RT_SESSION) : 0.0;
        if (src != nullptr && src == pair && session >= 1.0 &&
            session <= 4294967295.0 && std::floor(session) == session)
        {
            brake_cmd_valid = true;
            brake_cmd_ttl =
                std::max(0.0, ttl - 1.0);

            brake_cmd_position =
                static_cast<int>(
                    std::lround(
                        src->getSignal(
                            SME_BRAKE_POSITION)));

            brake_cmd_t_level =
                std::clamp(
                    src->getSignal(
                        SME_BRAKE_T_LEVEL),
                    0.0,
                    1.0);

            brake_cmd_force_selector =
                std::clamp(
                    static_cast<int>(
                        std::lround(
                            src->getSignal(
                                SME_BRAKE_FORCE_SELECTOR))),
                    0,
                    11);

            brake_cmd_field_current =
                std::max(
                    0.0,
                    src->getSignal(
                        SME_BRAKE_FIELD_CURRENT));

            brake_cmd_vuv_control =
                std::clamp(
                    src->getSignal(
                        SME_BRAKE_VUV_CONTROL),
                    0.0,
                    1.0);

            brake_cmd_excitation_contactors =
                src->getSignal(
                    SME_BRAKE_EXCITATION_CONTACTORS) > 0.5;

            brake_cmd_low_speed_shunt =
                src->getSignal(
                    SME_BRAKE_LOW_SPEED_SHUNT) > 0.5;

            brake_pair_role = 2;
            received_session = session;
        }
        else
        {
            brake_cmd_valid = false;
            brake_cmd_ttl = 0.0;
            brake_cmd_position = BRAKE_POS_0;
            brake_cmd_t_level = 0.0;
            brake_cmd_force_selector = 0;
            brake_cmd_field_current = 0.0;
            brake_cmd_vuv_control = 0.0;
            brake_cmd_excitation_contactors = false;
            brake_cmd_low_speed_shunt = false;
            brake_pair_role = 0;
        }
    }

    // Номер принятого источника только для теневой диагностики.
    brake_rt_observed_session = session_active ? brake_rt_session :
        static_cast<std::uint32_t>(received_session);

    // A missing frame is not an explicit release. Retain substitution demand
    // until a valid zero command is received (or local cab takes control).
    if (brake_cmd_valid && brake_cmd_position == BRAKE_POS_0)
        brake_rt_lost_demand = false;
    else if (!brake_cmd_valid && previous_follower_demand)
        brake_rt_lost_demand = true;

    // РТ ВЛ80С рассчитано на две спаренные секции.
    // TTL limits depth; explicit pair selection limits recipients.
    for (VL80SME *dst : {sme_fwd, sme_bwd})
    {
        const bool send = dst == pair && vl80_sme::sendTo(route, dst == sme_fwd, brake_cmd_ttl);
        dst->setSignal(SME_RT_SESSION, send ? double(brake_rt_session) : 0.0);
        if (send)
        {
            dst->setSignal(
                SME_BRAKE_CMD_TTL,
                brake_cmd_ttl);

            dst->setSignal(
                SME_BRAKE_POSITION,
                static_cast<double>(
                    brake_cmd_position));

            dst->setSignal(
                SME_BRAKE_T_LEVEL,
                brake_cmd_t_level);

            dst->setSignal(
                SME_BRAKE_FORCE_SELECTOR,
                static_cast<double>(
                    brake_cmd_force_selector));

            dst->setSignal(
                SME_BRAKE_FIELD_CURRENT,
                brake_cmd_field_current);

            dst->setSignal(
                SME_BRAKE_VUV_CONTROL,
                brake_cmd_vuv_control);

            dst->setSignal(
                SME_BRAKE_EXCITATION_CONTACTORS,
                brake_cmd_excitation_contactors
                ? 1.0 : 0.0);

            dst->setSignal(
                SME_BRAKE_LOW_SPEED_SHUNT,
                brake_cmd_low_speed_shunt
                ? 1.0 : 0.0);
        }
        else
        {
            vl80_sme::clearCommand(*dst, SME_BRAKE_CMD_TTL, SME_BRAKE_LOW_SPEED_SHUNT);
        }

        // Feedback only toward the accepted source. ACK is not proof of braking.
        const bool feedback = brake_cmd_valid && brake_pair_role == 2 && dst == pair;
        dst->setSignal(SME_RT_PAIR_ACK, feedback ? 1.0 : 0.0);
        dst->setSignal(SME_RT_ACK_SESSION, feedback ? received_session : 0.0);
        dst->setSignal(
            SME_BRAKE_FEEDBACK_FORCE_N,
            feedback ? calculateSectionRheostaticBrakeForceN() : 0.0);

        double local_max_ia = 0.0;
        for (auto *motor : traction_motor)
        {
            local_max_ia =
                std::max(
                    local_max_ia,
                    std::abs(
                        motor->getAncorCurrent()));
        }

        dst->setSignal(
            SME_BRAKE_FEEDBACK_MAX_IA,
            feedback ? local_max_ia : 0.0);

        dst->setSignal(
            SME_BRAKE_FEEDBACK_PROTECTION_TRIP,
            feedback && rt_protection_trip ? 1.0 : 0.0);
    }
}
