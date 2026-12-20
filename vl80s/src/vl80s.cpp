#include	<vl80s.h>
#include    "vl80s-signals.h"
#include    "filesystem.h"
#include    <core/get_module.h>
#include    <QDebug>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
VL80s::VL80s(QObject *parent) : Vehicle(parent)
{
    // В RRS 1.10 Vehicle::analogSignal — динамический std::vector.
    analogSignal.resize(SIGNALS_NUM_TOTAL);

    // Один VL80s = одна секция ВЛ80С = одна кабина.
    // Слоты управления создаёт Vehicle::initControlInputs по CabinesNum.
    // Не создаём собственный контейнер клавиатурных команд.
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
VL80s::~VL80s()
{

}


//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void VL80s::loadConfig(QString cfg_path)
{
    safety_equipment = SafetyEquipment::Classic;
    CfgReader cfg;
    if (cfg.load(cfg_path))
    {
        QString secName = "Settings";
        cfg.getInt(secName, "NativeControlSchema", native_control_schema);

        QString equipment = "CLASSIC";
        cfg.getString(secName, "SafetyEquipment", equipment);
        equipment = equipment.trimmed().toUpper();
        if (equipment == "KLUB-U")
        {
            safety_equipment = SafetyEquipment::KlubU;
#ifdef VL80_ENABLE_KLUB
            qWarning() << "VL80s: KLUB-U requested; shadow only, classic authority retained";
#else
            qWarning() << "VL80s: KLUB-U requested but not built; classic authority retained";
#endif
        }
        else if (equipment != "CLASSIC")
        {
            qWarning() << "VL80s: unknown SafetyEquipment" << equipment
                       << "; classic authority retained";
        }

        cfg.getDouble(secName, "ReductorCoeff", ip);
        cfg.getString(secName, "CouplingModule", coupling_module_name);
        cfg.getString(secName, "CouplingConfig", coupling_config_name);
        cfg.getBool(secName, "ReversHandleState", revers_handle_init_state);
        cfg.getBool(secName, "BrakeLockState", brake_lock_init_state);
        cfg.getInt(secName, "CombineCranePos", combine_crane_init_pos);
        cfg.getBool(secName, "ShutoffValveADBPpos", shutoff_ad_bp_init_state);
        cfg.getBool(secName, "ShutoffValveADILpos", shutoff_ad_il_init_state);
        cfg.getString(secName, "BrakeCraneModule", brake_crane_module_name);
        cfg.getString(secName, "BrakeCraneConfig", brake_crane_config_name);
        cfg.getInt(secName, "BrakeCraneInitPos", brake_crane_init_pos);
        cfg.getString(secName, "LocoCraneModule", loco_crane_module_name);
        cfg.getString(secName, "LocoCraneConfig", loco_crane_config_name);
        cfg.getDouble(secName, "LocoCraneInitPos", loco_crane_init_pos);
        cfg.getString(secName, "AirDistModule", airdist_module_name);
        cfg.getString(secName, "AirDistConfig", airdist_config_name);
        cfg.getDouble(secName, "MainReservoirVolume", main_reservoir_volume);
        cfg.getDouble(secName, "MainReservoirFlow", main_reservoir_leak_flow);
        cfg.getDouble(secName, "SupplyReservoirVolume", supply_reservoir_volume);
        cfg.getDouble(secName, "SupplyReservoirFlow", supply_reservoir_leak_flow);
        cfg.getDouble(secName, "PantReservoirVolume", pant_reservoir_volume);
        cfg.getDouble(secName, "PantReservoirFlow", pant_reservoir_leak_flow);
        cfg.getDouble(secName, "SwitchReservoirVolume", switch_reservoir_volume);
        cfg.getDouble(secName, "SwitchReservoirFlow", switch_reservoir_leak_flow);
    }
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void VL80s::initialization()
{
    FileSystem &fs = FileSystem::getInstance();
    QString modules_dir(fs.getModulesDir().c_str());
    QString custom_cfg_dir(fs.getVehiclesDir().c_str());
    custom_cfg_dir += fs.separator() + config_dir;

    initSME(modules_dir, custom_cfg_dir);

    initCouplings(modules_dir, custom_cfg_dir);

    initPneumoSupply(modules_dir, custom_cfg_dir);

    initBrakesControl(modules_dir, custom_cfg_dir);

    initBrakesEquipment(modules_dir, custom_cfg_dir);

    initPowerControlCircuit(modules_dir, custom_cfg_dir);

    initPowerCircuit(modules_dir, custom_cfg_dir);

    initSafetyDevices(modules_dir, custom_cfg_dir);
    initNativeControlInputs();
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void VL80s::preStep(const double& t)
{
    preStepCouplings(t);
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void VL80s::step(const double& t, const double& dt)
{
    // Сначала применяем команды IOController.
    stepControls(t, dt);

    stepSME(t, dt);

    stepCouplings(t, dt);

    stepPowerControlCircuit(t, dt);

    stepPneumoSupply(t, dt);

    stepBrakesControl(t, dt);

    stepBrakesEquipment(t, dt);

    stepSafetyDevices(t, dt);

    stepPowerCircuit(t, dt);

    // Анимации
    stepSignalsOutput(t, dt);

    // Озвучка
    stepSoundSignalsOutput(t, dt);

    // Отладочная строка
    stepDebugPrint(t, dt);    
}

GET_MODULE(VL80s)
