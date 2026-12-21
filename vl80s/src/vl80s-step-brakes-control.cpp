#include    "vl80s.h"
#include <vl80-controls.h>
#include    "vl80-brake-interaction.h"
#include <stdexcept>

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void VL80s::stepBrakesControl(double t, double dt)
{
    // Старый профиль не имеет источника команд в RRS devel.
    if (!isIOControlEnabled())
        throw std::runtime_error("VL80 brake controls require native schema 615");

    // Блокировочное устройство
    // TODO // Запрет на включение в неактивной кабине
    brake_lock->setFLpressure(main_reservoir->getPressure());
    brake_lock->setBPpressure(brakepipe->getPressure());
    brake_lock->setBCpressure(bc_line->getInputPressure());
    brake_lock->setCraneFLflow(brake_crane->getFLflow() + loco_crane->getFLflow());
    brake_lock->setCraneBPflow(brake_crane->getBPflow());
    brake_lock->setCraneBCflow(loco_crane->getBCflow());
    // Команды УБТ уже применены в stepControls().
    brake_lock->setControl(nullptr);
    brake_lock->step(t, dt);

    // Импульсная магистраль
    double il_flow = 0.0;

    // При исправном РТ КЭБ отключает воздействие ВР на локомотивные ТЦ.
    // При замещении 3ПК также отсоединяет ВР и выбирает поток ЭПВ1.
    if (!brake_interaction->isAirDistributorBlocked())
        il_flow += shutoff_ad_il->getFlowToPipe();

    il_flow += loco_crane->getILflow();

    anglecock_il_bwd->setHoseFlow(hose_il_bwd->getFlow());
    il_flow += anglecock_il_bwd->getFlowToPipe();

    // КЭБ стравливает ИМ при исправном РТ.
    // ЭПВ1 при срыве РТ наполняет ИМ до 1.5–1.8 кгс/см².
    il_flow += brake_interaction->calculateImpulseLineFlow(
        impulse_line->getPressure(),
        main_reservoir->getPressure());

    impulse_line->setFlow(il_flow);
    impulse_line->step(t, dt);

    // Поездной кран машиниста
    brake_crane->setFLpressure(brake_lock->getCraneFLpressure());
    brake_crane->setBPpressure(brake_lock->getCraneBPpressure());

    // Положение рукоятки (и отпуск КВТ) задаёт stepControls().
    brake_crane->setControl(nullptr);
    brake_crane->step(t, dt);

    // Кран вспомогательного тормоза
    loco_crane->setFLpressure(brake_lock->getCraneFLpressure());
    loco_crane->setBCpressure(brake_lock->getCraneBCpressure());
    loco_crane->setILpressure(impulse_line->getPressure());

    // Положение рукоятки (и отпуск КВТ) задаёт stepControls().
    loco_crane->setControl(nullptr);
    loco_crane->step(t, dt);

    // Магистраль тормозных цилиндров
    double bc_flow = 0.0;
    bc_flow += brake_lock->getBCflow();

    anglecock_bc_fwd->setHoseFlow(hose_bc_fwd->getFlow());
    bc_flow += anglecock_bc_fwd->getFlowToPipe();

    anglecock_bc_bwd->setHoseFlow(hose_bc_bwd->getFlow());
    bc_flow += anglecock_bc_bwd->getFlowToPipe();

    bc_line->setInputFlow(bc_flow);
    bc_line->setPipePressure1(brake_mech[TROLLEY_FWD]->getBCpressure());
    bc_line->setPipePressure2(bc_pressure_relay->getControlPressure());
    bc_line->step(t, dt);

    // Повторительное реле давления управляет давлением в ТЦ задней тележки
    bc_pressure_relay->setFLpressure(main_reservoir->getPressure());
    bc_pressure_relay->setControlFlow(bc_line->getPipeFlow2());
    bc_pressure_relay->setPipePressure(brake_mech[TROLLEY_BWD]->getBCpressure());
    bc_pressure_relay->step(t, dt);

    // Концевой кран импульсной магистрали сзади
    anglecock_il_bwd->setPipePressure(impulse_line->getPressure());
    anglecock_il_bwd->setControl(nullptr); // Единственная команда — COMMON в stepControls.
    anglecock_il_bwd->step(t, dt);

    // Рукав импульсной магистрали сзади
    hose_il_bwd->setPressure(anglecock_il_bwd->getPressureToHose());
    hose_il_bwd->setFlowCoeff(anglecock_il_bwd->getFlowCoeff());
    hose_il_bwd->setVehiclePosition(profile_point_data.position,
                                    -profile_point_data.right,
                                    -profile_point_data.orth,
                                    profile_point_data.up);
    applyHoseControl(CTRL_HOSE_IL_BWD, hose_il_bwd);
    hose_il_bwd->step(t, dt);

    // Концевые краны магистрали тормозных цилиндров
    anglecock_bc_fwd->setPipePressure(bc_line->getInputPressure());
    anglecock_bc_fwd->setControl(nullptr); // Единственная команда — COMMON в stepControls.
    anglecock_bc_fwd->step(t, dt);

    anglecock_bc_bwd->setPipePressure(bc_line->getInputPressure());
    anglecock_bc_bwd->setControl(nullptr); // Единственная команда — COMMON в stepControls.
    anglecock_bc_bwd->step(t, dt);

    // Рукава магистрали тормозных цилиндров
    hose_bc_fwd->setPressure(anglecock_bc_fwd->getPressureToHose());
    hose_bc_fwd->setFlowCoeff(anglecock_bc_fwd->getFlowCoeff());
    hose_bc_fwd->setVehiclePosition(profile_point_data.position,
                                    profile_point_data.right,
                                    profile_point_data.orth,
                                    profile_point_data.up);
    applyHoseControl(CTRL_HOSE_BC_FWD, hose_bc_fwd);
    hose_bc_fwd->step(t, dt);

    hose_bc_bwd->setPressure(anglecock_bc_bwd->getPressureToHose());
    hose_bc_bwd->setFlowCoeff(anglecock_bc_bwd->getFlowCoeff());
    hose_bc_bwd->setVehiclePosition(profile_point_data.position,
                                    -profile_point_data.right,
                                    -profile_point_data.orth,
                                    profile_point_data.up);
    applyHoseControl(CTRL_HOSE_BC_BWD, hose_bc_bwd);
    hose_bc_bwd->step(t, dt);
}