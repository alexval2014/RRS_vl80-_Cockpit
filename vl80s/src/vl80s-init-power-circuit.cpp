#include    <vl80s.h>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void VL80s::initPowerCircuit(const QString &modules_dir,
                             const QString &custom_cfg_dir)
{
    // Пантограф
    pantograph->read_config("pantograph", custom_cfg_dir);
    // TODO // Заготовка под энергоснабжение с инфраструктуры маршрута
    addRailwayConnector(pantograph, 4.6);

    // Блоки силовых аппаратов
    power_units->read_config("power-units", custom_cfg_dir);

    initTractionPower(modules_dir, custom_cfg_dir);
    initRheostaticBrake(modules_dir, custom_cfg_dir);
    initThermalPower(modules_dir, custom_cfg_dir);
    initFaultModel(modules_dir, custom_cfg_dir);
    initAuxMachines(modules_dir, custom_cfg_dir);
}
