#include "vl80s.h"

#include "vl80-safety-device.h"
#include "vl80-sl2m.h"

#include <ALSN-coil.h>
#include <ALSN-decoder.h>
#include <automatic-train-stop.h>

#ifdef VL80_ENABLE_KLUB
#include <klub.h>
#include <speedmap.h>
#include <QDebug>
#endif

void VL80s::stepSafetyDevices(const double &t, const double &dt)
{
    // dir учитывает ориентацию данной секции в составе.
    coil_ALSN->setDirection(dir);
    coil_ALSN->step(t, dt);

    alsn_decoder->setCoilSignal(coil_ALSN->getCode());
    alsn_decoder->step(t, dt);

#ifdef VL80_ENABLE_KLUB
    // Feed the experimental KLUB from the existing section model.
    // Shadow calculation only: classic safety retains control authority.
    if (klub_BEL && klub_speedmap)
    {
        klub_speedmap->setDirection(dir);
        klub_BEL->setVoltage(shield_210->getOutputVoltage(Shield_210::N0));
        klub_BEL->setCoord(profile_point_data.position);
        klub_BEL->setRailCoord(profile_point_data.railway_coord);
        klub_BEL->setVelocity(wheel_omega[0] * wheel_diameter[0] / 2.0);
        const bool key_on = epk->isKeyOn();
        klub_BEL->setKeyEPK(key_on);
        klub_BEL->setAlsnCode(alsn_decoder->getCode());
        klub_BEL->setRBstate(key_on && rb_state);
        klub_BEL->setRBSstate(key_on && rbs_state);
        // No identified shunting switch yet; retain train-mode default.
        // SpeedMap::step is empty in RRS; topology supplies its inputs.
        klub_BEL->step(t, dt);
    }
#endif

    speed_meter->setOmega(wheel_omega[0]);
    speed_meter->step(t, dt);

    safety_device->setAlsnCode(alsn_decoder->getCode());
    safety_device->setRBstate(rb_state);
    safety_device->setRBSstate(rbs_state);
    safety_device->setKeyEPK(epk->isKeyOn());
    safety_device->setVelocity(speed_meter->getVelocity());

    // В текущем VL80s отдельный орган "Маневровый/Поездной"
    // пока не идентифицирован. Не выдумываем его.
    safety_device->setShuntingModeState(false);
    safety_device->step(t, dt);

    epk->setFLpressure(main_reservoir->getPressure());
    epk->setBPpressure(brakepipe->getPressure());
    epk->setPowered(safetyEPKPowered());
    epk->step(t, dt);

#ifdef VL80_ENABLE_KLUB
    // Сравниваем выходы после расчёта обеих систем и физической модели ЭПК.
    // Не подменяем питание катушки, состояние ключа или команды СМЕ.
    if (safety_equipment == SafetyEquipment::KlubU && klub_BEL && klub_speedmap)
    {
        const bool display_on = klub_BEL->isDisplayON();
        const bool raw_coil = klub_BEL->getEPKstate();
        const bool raw_traction = klub_BEL->isTractionAllowed();
        const bool map_linked = klub_speedmap->isLinked();
        const double map_current = klub_speedmap->getCurrentLimit();
        const double map_next = klub_speedmap->getNextLimit();
        // 300/300 — возможное отсутствие данных; связь сама по себе
        // не доказывает наличие действительных ограничений маршрута.
        const bool map_fallback = !map_linked || (map_current == 300.0 && map_next == 300.0);
        const bool classic_coil = epk->isPowered();
        const bool key_on = epk->isKeyOn();
        const bool whistle = epk->isWhistle();
        const bool emergency = epk->getEmergencyBrakeContact();
        const int flags = (display_on ? 1 : 0) | (raw_coil ? 2 : 0) |
            (raw_traction ? 4 : 0) | (map_linked ? 8 : 0) |
            (map_fallback ? 16 : 0) | (classic_coil ? 32 : 0) |
            (key_on ? 64 : 0) | (whistle ? 128 : 0) | (emergency ? 256 : 0) |
            (traction_cmd_valid ? 512 : 0) | (traction_cmd_enable ? 1024 : 0);
        if (flags != safety_output_last_flags)
        {
            safety_output_last_flags = flags;
            qInfo() << "VL80 KLUB outputs (shadow only):" << static_cast<const void *>(this)
                    << "display=" << display_on << "raw_coil=" << raw_coil
                    << "raw_traction=" << raw_traction << "map_linked=" << map_linked
                    << "map_fallback=" << map_fallback << "map_limits=" << map_current << map_next
                    << "classic_coil=" << classic_coil << "key_on=" << key_on
                    << "whistle=" << whistle << "emergency=" << emergency
                    << "SME_cmd_valid=" << traction_cmd_valid << "SME_enable=" << traction_cmd_enable;
        }
    }
#endif
}

// Keep the existing classic contract exactly: EPK coil from UKBM,
// traction interlock from the validated SME command. Shadow KLUB has no authority.
bool VL80s::safetyEPKPowered()
{
    return safety_device->getEPKstate();
}

bool VL80s::safetyTractionAllowed()
{
    // The local source already includes its EPK key and UBT in ENABLE.
    // Followers must not require a second active EPK key.
    return traction_cmd_valid && traction_cmd_enable &&
           (!km->isReversHandle() || epk->isKeyOn());
}
