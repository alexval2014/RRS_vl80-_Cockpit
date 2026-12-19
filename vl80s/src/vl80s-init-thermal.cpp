#include "vl80s.h"

#include "vl80-thermal-node.h"

void VL80s::initThermalPower(const QString &modules_dir,
                             const QString &custom_cfg_dir)
{
    (void)modules_dir;

    for (auto &node : ted_thermal)
    {
        node = new VL80ThermalNode();
        node->read_config(
            "thermal-NB-418K6",
            custom_cfg_dir);
    }

    for (auto &node : vu_thermal)
    {
        node = new VL80ThermalNode();
        node->read_config(
            "thermal-VUK-4000T-02",
            custom_cfg_dir);
    }

    pra_thermal = new VL80ThermalNode();
    pra_thermal->read_config(
        "thermal-PRA-48",
        custom_cfg_dir);

    for (auto &node : rs_thermal)
    {
        node = new VL80ThermalNode();
        node->read_config(
            "thermal-RS-53",
            custom_cfg_dir);
    }

    for (auto &node : brake_resistor_thermal)
    {
        node = new VL80ThermalNode();
        node->read_config(
            "thermal-BTR-171",
            custom_cfg_dir);
    }
}
