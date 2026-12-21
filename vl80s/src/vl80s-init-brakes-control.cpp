#include    "vl80s.h"
#include    <QDir>
#include    <pneumo-brake-lock.h>
#include    <brake-crane.h>
#include    <loco-crane.h>
#include    <core/load_module.h>

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void VL80s::initBrakesControl(const QString &modules_dir, const QString &custom_cfg_dir)
{
    // Блокировочное устройство
    brake_lock = new PneumoBrakeLock();
    brake_lock->read_config("ubt367m");
    brake_lock->insertLockHandle(brake_lock_init_state);
    brake_lock->setStateOn(brake_lock_init_state);
    brake_lock->setCombineCranePosition(combine_crane_init_pos);

    // Поездной кран машиниста
    brake_crane = LOAD_MODULE(
                BrakeCrane,
                modules_dir + QDir::separator() + brake_crane_module_name);
    brake_crane->read_config(brake_crane_config_name);
    brake_crane->setHandlePosition(brake_crane_init_pos - 1);

    // Кран вспомогательного тормоза
    loco_crane = LOAD_MODULE(
                LocoCrane,
                modules_dir + QDir::separator() + loco_crane_module_name);
    loco_crane->read_config(loco_crane_config_name);
    loco_crane->setHandlePosition(loco_crane_init_pos);

    double volume = length * 0.0343 * 0.0343 * Physics::PI / 4.0;
    // Импульсная магистраль
    impulse_line = new Reservoir(volume);
    // Магистраль тормозных цилиндров
    bc_line = new PneumoSplitter();
    bc_line->read_config("bc-splitter", custom_cfg_dir);

    // Повторительное реле давления в ТЦ задней тележки
    bc_pressure_relay = new PneumoRelay();
    bc_pressure_relay->read_config("rd304");

    // Концевой кран импульсной магистрали сзади
    anglecock_il_bwd = new PneumoAngleCock();
    anglecock_il_bwd->setKeySymbolOpen(KEY_9);
    anglecock_il_bwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_il_bwd->setKeySymbolClose(KEY_9);
    anglecock_il_bwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_il_bwd->read_config("pneumo-anglecock-IL", custom_cfg_dir); // Потом перенести конфиг в дефолтные и читать оттуда

    // Рукав импульсной магистрали сзади
    hose_il_bwd = new PneumoHose();
    hose_il_bwd->setKeySymbolConnect(KEY_0);
    hose_il_bwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_il_bwd->setKeySymbolDisconnect(KEY_0);
    hose_il_bwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_il_bwd->setCustomConfigDir(config_dir);
    hose_il_bwd->read_config("pneumo-hose-IL", custom_cfg_dir); // Потом перенести конфиг в дефолтные и читать оттуда
    backward_connectors.push_back(hose_il_bwd);

    // Концевые краны магистрали тормозных цилиндров
    anglecock_bc_fwd = new PneumoAngleCock();
    anglecock_bc_fwd->setKeySymbolOpen(KEY_F10);
    anglecock_bc_fwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_bc_fwd->setKeySymbolClose(KEY_F10);
    anglecock_bc_fwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_bc_fwd->read_config("pneumo-anglecock-BC");

    anglecock_bc_bwd = new PneumoAngleCock();
    anglecock_bc_bwd->setKeySymbolOpen(KEY_F11);
    anglecock_bc_bwd->setKeyModifierOpen(MODIFIER_OnlyShift);
    anglecock_bc_bwd->setKeySymbolClose(KEY_F11);
    anglecock_bc_bwd->setKeyModifierClose(MODIFIER_OnlyControl);
    anglecock_bc_bwd->read_config("pneumo-anglecock-BC");

    // Рукава магистрали тормозных цилиндров
    hose_bc_fwd = new PneumoHose();
    hose_bc_fwd->setKeySymbolConnect(KEY_F9);
    hose_bc_fwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_bc_fwd->setKeySymbolDisconnect(KEY_F9);
    hose_bc_fwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_bc_fwd->read_config("pneumo-hose-BC", custom_cfg_dir);
    forward_connectors.push_back(hose_bc_fwd);

    hose_bc_bwd = new PneumoHose();
    hose_bc_bwd->setKeySymbolConnect(KEY_F12);
    hose_bc_bwd->setKeyModifierConnect(MODIFIER_OnlyShift);
    hose_bc_bwd->setKeySymbolDisconnect(KEY_F12);
    hose_bc_bwd->setKeyModifierDisconnect(MODIFIER_OnlyControl);
    hose_bc_bwd->read_config("pneumo-hose-BC", custom_cfg_dir);
    backward_connectors.push_back(hose_bc_bwd);

    // Этап 6.6: координация РТ / пневматики
    initBrakeInteraction(modules_dir, custom_cfg_dir);
}
