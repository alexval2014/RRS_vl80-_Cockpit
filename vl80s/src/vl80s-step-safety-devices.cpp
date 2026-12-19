#include "vl80s.h"

#include "vl80-safety-device.h"
#include "vl80-sl2m.h"

#include <ALSN-coil.h>
#include <ALSN-decoder.h>
#include <automatic-train-stop.h>

#ifdef VL80_ENABLE_KLUB
#include <klub.h>
#include <speedmap.h>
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
}

// Keep the existing classic contract exactly: EPK coil from UKBM,
// traction interlock from the EPK key. Shadow KLUB has no authority.
bool VL80s::safetyEPKPowered()
{
    return safety_device->getEPKstate();
}

bool VL80s::safetyTractionAllowed()
{
    return epk->isKeyOn();
}
