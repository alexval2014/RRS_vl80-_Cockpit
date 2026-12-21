#include    "vl80s.h"

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void VL80s::initPneumoSupply(const QString &modules_dir, const QString &custom_cfg_dir)
{
    (void) modules_dir;
    (void) custom_cfg_dir;

    // ПВУ7 - контроль давления в резервуаре управления
    pvu7->read_config("PVU7", custom_cfg_dir);

    // Контактор пуска вспомогательного компрессора
    K135->read_config("mk-69", custom_cfg_dir);
    K135->setInitContactState(K135_ON_AUX_COMPRESSOR, false);

    // Двигатель вспомогательного компрессора
    aux_compr_motor->read_config("P11M", custom_cfg_dir);

    // Вспомогательный компрессор
    aux_compr = new Compressor();
    aux_compr->read_config("KB-1V", custom_cfg_dir);

    // Резервуар главного выключателя
    switch_reservoir = new Reservoir(switch_reservoir_volume);
    switch_reservoir->setLeakCoeff(switch_reservoir_leak_flow);

    // Пневморедуктор к резервуару токоприёмника
    pneumoreducer_pant = new PneumoReducer();
    pneumoreducer_pant->read_config("pneumo-reducer");

    // Разобщительный кран резервуара токоприёмника
    shutoff_pant = new PneumoShutoffValve();
    shutoff_pant->read_config("pneumo-shutoff-valve", custom_cfg_dir); // Потом перенести конфиг в дефолтные и читать оттуда
    shutoff_pant->open();
    shutoff_pant->setKeyCode(KEY_Backslash);

    // Резервуар токоприемника
    pant_reservoir = new Reservoir(pant_reservoir_volume);
    pant_reservoir->setLeakCoeff(pant_reservoir_leak_flow);

    // Вентиль защиты ВЗ
    valve_vz104 = new PneumoElectroValve();
    valve_vz104->read_config("pneumo-electro-valve-atm", custom_cfg_dir); // Потом перенести конфиг в дефолтные и читать оттуда

    // Вентиль токоприёмника КЭП6
    valve_kep6 = new PneumoElectroValve();
    valve_kep6->read_config("pneumo-electro-valve-atm", custom_cfg_dir); // Потом перенести конфиг в дефолтные и читать оттуда

    // ПВУ1 - контроль давления в магистрали пневмоблокировок и токоприёмника
    pvu1->read_config("PVU1", custom_cfg_dir);

    // Регулятор давления в главных резервуарах
    press_reg = new PressureRegulator();
    press_reg->read_config("pressure-regulator");

    // Мотор-компрессор
    motor_compressor = new ACMotorCompressor();
    motor_compressor->read_config("motor-compressor-ac");

    // Главный резервуар и питательная магистраль
    main_reservoir = new Reservoir(main_reservoir_volume);
    main_reservoir->setLeakCoeff(main_reservoir_leak_flow);

    horn = new TrainHorn(this);
    horn->read_config("train-horn");
    horn->lockManualControl(true);

    sand_system = new VL80NativeSandingSystem(this);
    sand_system->read_config("sanding-system");
    sand_system->setSandLevel(1.0); // Временно полный бункер; масса из штатного конфига.

    // Концевые краны питательной магистрали
    anglecock_fl_fwd = new PneumoAngleCock();
    anglecock_fl_fwd->setKeySymbolOpen(KEY_F6);
    anglecock_fl_fwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_fl_fwd->setKeySymbolClose(KEY_F6);
    anglecock_fl_fwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_fl_fwd->read_config("pneumo-anglecock-FL");

    anglecock_fl_bwd = new PneumoAngleCock();
    anglecock_fl_bwd->setKeySymbolOpen(KEY_F7);
    anglecock_fl_bwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_fl_bwd->setKeySymbolClose(KEY_F7);
    anglecock_fl_bwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_fl_bwd->read_config("pneumo-anglecock-FL");

    // Рукава питательной магистрали
    hose_fl_fwd = new PneumoHose();
    hose_fl_fwd->setKeySymbolConnect(KEY_F5);
    hose_fl_fwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_fl_fwd->setKeySymbolDisconnect(KEY_F5);
    hose_fl_fwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_fl_fwd->read_config("pneumo-hose-FL", custom_cfg_dir);
    forward_connectors.push_back(hose_fl_fwd);

    hose_fl_bwd = new PneumoHose();
    hose_fl_bwd->setKeySymbolConnect(KEY_F8);
    hose_fl_bwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_fl_bwd->setKeySymbolDisconnect(KEY_F8);
    hose_fl_bwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_fl_bwd->read_config("pneumo-hose-FL", custom_cfg_dir);
    backward_connectors.push_back(hose_fl_bwd);
}
