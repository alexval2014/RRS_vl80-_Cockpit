#include "vl80s.h"

#include "vl80-safety-device.h"
#include "vl80-sl2m.h"

#include <ALSN-coil.h>
#include <ALSN-decoder.h>
#include <automatic-train-stop.h>
#include <core/load_module.h>

#include <QDir>

#ifdef VL80_ENABLE_KLUB
#include <klub.h>
#include <filesystem.h>
#include <speedmap.h>
#endif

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

#ifdef VL80_ENABLE_KLUB
    // One section, one cab. Both topology receivers use the same end.
    klub_speedmap = new SpeedMap();
    klub_speedmap->setDirection(1);
    addRailwayConnector(klub_speedmap, length / 2.0);

    klub_BEL = new KLUB(this);
    klub_BEL->setTrainLength(length);
    klub_BEL->setSpeedMapModule(klub_speedmap);
    klub_BEL->setCoilALSNModule(coil_ALSN);
    klub_BEL->setMaxVelocity(110.0); // provisional VL80S default, config follows
    // Same station-map format and route-relative path as upstream EP1m.
    FileSystem &fs = FileSystem::getInstance();
    QString path = fs.getRouteRootDir().c_str();
    path += QDir::separator() + route_dir;
    path += QDir::separator() + QString("topology");
    path += QDir::separator() + QString("stations.conf");
    klub_BEL->loadStationsMap(path);

    // Shadow calculation only; no EPK/traction authority yet.
#endif
}
