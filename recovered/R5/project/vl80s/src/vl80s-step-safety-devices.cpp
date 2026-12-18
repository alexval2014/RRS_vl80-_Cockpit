#include "vl80s.h"

#include "vl80-safety-device.h"
#include "vl80-sl2m.h"

#include <ALSN-coil.h>
#include <ALSN-decoder.h>
#include <automatic-train-stop.h>

void VL80s::stepSafetyDevices(const double &t, const double &dt)
{
    // dir учитывает ориентацию данной секции в составе.
    coil_ALSN->setDirection(dir);
    coil_ALSN->step(t, dt);

    alsn_decoder->setCoilSignal(coil_ALSN->getCode());
    alsn_decoder->step(t, dt);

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
    epk->setPowered(safety_device->getEPKstate());
    epk->step(t, dt);
}
