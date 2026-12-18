#include "vl80s.h"

#include "vl80-brake-resistor.h"
#include "vl80-brake-switch.h"
#include "vl80-burt125.h"
#include "vl80-line-contactor.h"
#include "vl80-vuv60.h"

void VL80s::initRheostaticBrake(const QString &modules_dir,
                                const QString &custom_cfg_dir)
{
    (void)modules_dir;

    brake_switch = new VL80BrakeSwitch();
    brake_switch->read_config(
        "brake-switch-49-50",
        custom_cfg_dir);

    burt = new VL80BURT125();
    burt->read_config(
        "BURT-125",
        custom_cfg_dir);

    vuv60 = new VL80VUV60();
    vuv60->read_config(
        "VUV-60",
        custom_cfg_dir);

    for (auto &r : brake_resistor)
    {
        r = new VL80BrakeResistor();
        r->read_config(
            "brake-resistor-vl80s",
            custom_cfg_dir);
    }

    for (auto &k : excitation_contactor)
    {
        k = new VL80LineContactor();
    }
}
