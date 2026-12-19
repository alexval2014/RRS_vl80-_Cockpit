#include "vl80s.h"

#include "vl80-sme-connector.h"
#include "vl80-sme-signals.h"
#include "vl80-sme-transport.h"

void VL80s::updateAuxSME()
{
    constexpr double SOURCE_TTL = 4.0;

    const auto route = vl80_sme::commandRoute(km->isReversHandle(),
        *sme_fwd, *sme_bwd, SME_AUX_CMD_TTL, SOURCE_TTL);
    const bool local_master = route == vl80_sme::Route::Local;

    if (local_master)
    {
        aux_cmd_valid = true;
        aux_cmd_ttl = SOURCE_TTL;

        aux_cmd_master =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_AUX_MASHINES) > 0.5f;

        aux_cmd_phase_start =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_PHASE_SPLITTER) > 0.5f;

        aux_cmd_compressor =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_COMPRESSORS) > 0.5f;

        aux_cmd_fan1 =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_FAN1) > 0.5f;

        aux_cmd_fan2 =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_FAN2) > 0.5f;

        aux_cmd_fan3 =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_FAN3) > 0.5f;

        aux_cmd_fan4 =
            shield_224->getTumblerPos(
                Shield_224::TUMBLER_FAN4) > 0.5f;


        // Stage 6.9C: only the leading/control section injects the
        // low-oil command. It then propagates to relay 247 on all sections.
        aux_cmd_low_oil_temp =
            shield_227->getTumblerPos(
                Shield_227::TUMBLER_LOW_OIL_TEMPERATURE) > 0.5f;
    }
    else
    {
        VL80SME *src = route == vl80_sme::Route::Forward ? sme_fwd :
                       route == vl80_sme::Route::Backward ? sme_bwd : nullptr;
        const double ttl = src ? src->getSignal(SME_AUX_CMD_TTL) : 0.0;

        if (src != nullptr)
        {
            aux_cmd_valid = true;
            aux_cmd_ttl = ttl - 1.0;

            aux_cmd_master =
                src->getSignal(
                    SME_AUX_MASTER) > 0.5;

            aux_cmd_phase_start =
                src->getSignal(
                    SME_AUX_PHASE_START) > 0.5;

            aux_cmd_compressor =
                src->getSignal(
                    SME_AUX_COMPRESSOR) > 0.5;

            aux_cmd_fan1 =
                src->getSignal(
                    SME_AUX_FAN1) > 0.5;

            aux_cmd_fan2 =
                src->getSignal(
                    SME_AUX_FAN2) > 0.5;

            aux_cmd_fan3 =
                src->getSignal(
                    SME_AUX_FAN3) > 0.5;

            aux_cmd_fan4 =
                src->getSignal(
                    SME_AUX_FAN4) > 0.5;


            aux_cmd_low_oil_temp =
                src->getSignal(
                    SME_AUX_LOW_OIL_TEMP) > 0.5;
        }
        else
        {
            aux_cmd_valid = false;
            aux_cmd_ttl = 0.0;
            aux_cmd_master = false;
            aux_cmd_phase_start = false;
            aux_cmd_compressor = false;
            aux_cmd_fan1 = false;
            aux_cmd_fan2 = false;
            aux_cmd_fan3 = false;
            aux_cmd_fan4 = false;
            aux_cmd_low_oil_temp = false;
        }
    }

    for (VL80SME *dst : {sme_fwd, sme_bwd})
    {
        if (!vl80_sme::sendTo(route, dst == sme_fwd, aux_cmd_ttl))
        {
            vl80_sme::clearCommand(*dst, SME_AUX_CMD_TTL, SME_AUX_LOW_OIL_TEMP);
            continue;
        }
        dst->setSignal(
            SME_AUX_CMD_TTL,
            aux_cmd_ttl);

        dst->setSignal(
            SME_AUX_MASTER,
            aux_cmd_master ? 1.0 : 0.0);

        dst->setSignal(
            SME_AUX_PHASE_START,
            aux_cmd_phase_start ? 1.0 : 0.0);

        dst->setSignal(
            SME_AUX_COMPRESSOR,
            aux_cmd_compressor ? 1.0 : 0.0);

        dst->setSignal(
            SME_AUX_FAN1,
            aux_cmd_fan1 ? 1.0 : 0.0);

        dst->setSignal(
            SME_AUX_FAN2,
            aux_cmd_fan2 ? 1.0 : 0.0);

        dst->setSignal(
            SME_AUX_FAN3,
            aux_cmd_fan3 ? 1.0 : 0.0);

        dst->setSignal(
            SME_AUX_FAN4,
            aux_cmd_fan4 ? 1.0 : 0.0);


        dst->setSignal(
            SME_AUX_LOW_OIL_TEMP,
            aux_cmd_low_oil_temp ? 1.0 : 0.0);
    }
}
