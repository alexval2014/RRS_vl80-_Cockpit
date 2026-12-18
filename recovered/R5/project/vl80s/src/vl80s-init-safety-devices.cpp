#include "vl80s.h"

#include "vl80-safety-device.h"
#include "vl80-sl2m.h"

#include <ALSN-coil.h>
#include <ALSN-decoder.h>
#include <automatic-train-stop.h>
#include <core/load_module.h>

#include <QDir>

void VL80s::initSafetyDevices(const QString &modules_dir,
                              const QString &custom_cfg_dir)
{
    // Один VL80s = одна секция = одна кабина.
    coil_ALSN = new CoilALSN();
    coil_ALSN->setDirection(1);
    addRailwayConnector(coil_ALSN, length / 2.0);

    alsn_decoder = new DecoderALSN();
    alsn_decoder->read_config("ALSN-decoder");

    speed_meter = new VL80SL2M();
    speed_meter->read_config("3SL-2M", custom_cfg_dir);
    speed_meter->setWheelDiameter(wheel_diameter[0]);

    safety_device = new VL80SafetyDevice();

    epk = LOAD_MODULE(
        AutoTrainStop,
        modules_dir + QDir::separator() + "epk150");

    epk->read_config("epk150");
}
