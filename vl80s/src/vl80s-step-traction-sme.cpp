#include "vl80s.h"
#include "km-84.h"
#include "vl80-sme-connector.h"
#include "vl80-sme-signals.h"
#include "vl80-sme-transport.h"

void VL80s::updateTractionSME()
{
    constexpr double SOURCE_TTL = 4.0;

    const auto route = vl80_sme::commandRoute(km->isReversHandle(),
        *sme_fwd, *sme_bwd, SME_TRACTION_CMD_TTL, SOURCE_TTL);
    const bool local_master = route == vl80_sme::Route::Local;

    if (local_master)
    {
        traction_cmd_valid = true;
        traction_cmd_ttl = SOURCE_TTL;
        traction_cmd_main_pos = km->getMainPositionIndex();
        traction_cmd_revers_pos = km->getReversPositionIndex();

        traction_cmd_enable =
            (shield_223->getTumblerPos(
                Shield_223::TUMBLER_CTRL_CIRCUIT) > 0.5f) &&
            brake_lock->isStateOn() &&
            epk->isKeyOn();

        traction_cmd_gv_state =
            shield_223->getTumblerPos(
                Shield_223::TUMBLER_GV_OFF) > 0.5f;

        traction_cmd_gv_return =
            shield_223->getTumblerPos(
                Shield_223::TUMBLER_GV_ON) > 0.5f;
    }
    else
    {
        VL80SME *src = route == vl80_sme::Route::Forward ? sme_fwd :
                       route == vl80_sme::Route::Backward ? sme_bwd : nullptr;
        const double ttl = src ? src->getSignal(SME_TRACTION_CMD_TTL) : 0.0;

        if (src != nullptr)
        {
            traction_cmd_valid = true;
            traction_cmd_ttl = ttl - 1.0;
            traction_cmd_main_pos =
                static_cast<int>(src->getSignal(
                    SME_TRACTION_MAIN_POS));
            traction_cmd_revers_pos =
                static_cast<int>(src->getSignal(
                    SME_TRACTION_REVERS_POS));
            traction_cmd_enable =
                src->getSignal(SME_TRACTION_ENABLE) > 0.5;
            traction_cmd_gv_state =
                src->getSignal(SME_TRACTION_GV_STATE) > 0.5;
            traction_cmd_gv_return =
                src->getSignal(SME_TRACTION_GV_RETURN) > 0.5;
        }
        else
        {
            traction_cmd_valid = false;
            traction_cmd_ttl = 0.0;
            traction_cmd_main_pos = POS_0;
            traction_cmd_revers_pos = REVERS_POS_0;
            traction_cmd_enable = false;
            traction_cmd_gv_state = false;
            traction_cmd_gv_return = false;
        }
    }

    // Пакет идёт от источника, но не отражается обратно.
    for (VL80SME *dst : {sme_fwd, sme_bwd})
    {
        if (!vl80_sme::sendTo(route, dst == sme_fwd, traction_cmd_ttl))
        {
            vl80_sme::clearCommand(*dst, SME_TRACTION_CMD_TTL, SME_TRACTION_GV_RETURN);
            continue;
        }
        dst->setSignal(SME_TRACTION_CMD_TTL,
                       traction_cmd_ttl);
        dst->setSignal(SME_TRACTION_MAIN_POS,
                       static_cast<double>(
                           traction_cmd_main_pos));
        dst->setSignal(SME_TRACTION_REVERS_POS,
                       static_cast<double>(
                           traction_cmd_revers_pos));
        dst->setSignal(SME_TRACTION_ENABLE,
                       traction_cmd_enable ? 1.0 : 0.0);
        dst->setSignal(SME_TRACTION_GV_STATE,
                       traction_cmd_gv_state ? 1.0 : 0.0);
        dst->setSignal(SME_TRACTION_GV_RETURN,
                       traction_cmd_gv_return ? 1.0 : 0.0);
    }
}
