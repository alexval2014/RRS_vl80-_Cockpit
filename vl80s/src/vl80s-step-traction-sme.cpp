#include "vl80s.h"
#include "km-84.h"
#include "vl80-sme-connector.h"
#include "vl80-sme-signals.h"

void VL80s::updateTractionSME()
{
    constexpr double SOURCE_TTL = 4.0;

    const bool local_master = km->isReversHandle();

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
        const double ttl_fwd =
            sme_fwd->getSignal(SME_TRACTION_CMD_TTL);
        const double ttl_bwd =
            sme_bwd->getSignal(SME_TRACTION_CMD_TTL);

        VL80SME *src = nullptr;
        double ttl = 0.0;

        if ((ttl_fwd >= ttl_bwd) && (ttl_fwd > 0.5))
        {
            src = sme_fwd;
            ttl = ttl_fwd;
        }
        else if (ttl_bwd > 0.5)
        {
            src = sme_bwd;
            ttl = ttl_bwd;
        }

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

    // TTL packet can propagate in either physical direction.
    // Looped stale packets decay and disappear after <= 4 hops.
    for (VL80SME *dst : {sme_fwd, sme_bwd})
    {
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
