#include    "vl80s.h"
#include <vl80-controls.h>

//------------------------------------------------------------------------
//
//------------------------------------------------------------------------
void VL80s::initBrakeDevices(double p0, double pBP, double pFL)
{
    // Инициализация давления в питательной магистрали
    main_reservoir->setY(0, pFL);
    anglecock_fl_fwd->setPipePressure(pFL);
    anglecock_fl_bwd->setPipePressure(pFL);
    hose_fl_fwd->setPressure(pFL);
    hose_fl_bwd->setPressure(pFL);

    // Инициализация давления в приборах управления тормозами
    brake_lock->init(pBP, pFL);
    epk->init(pBP, pFL);
    brake_crane->setChargePressure(p0);
    brake_crane->init(pBP, pFL);
    loco_crane->init(pBP, pFL);

    // Инициализация давления в тормозной магистрали
    brakepipe->setY(0, pBP);
    anglecock_bp_fwd->setPipePressure(pBP);
    anglecock_bp_bwd->setPipePressure(pBP);
    hose_bp_fwd->setPressure(pBP);
    hose_bp_bwd->setPressure(pBP);

    air_dist->init(pBP, pFL);

    supply_reservoir->setY(0, pBP);

    // Инициализация давлений в резервуарах токоприемника и ГВ
    switch_reservoir->setY(0, pFL);
    pant_reservoir->setY(0, min(0.5, pFL));

    // Состояние рукава и концевого крана импульсной магистрали сзади
    const bool il_bwd_linked = hose_il_bwd->isLinked();
    if (il_bwd_linked)
    {
        hose_il_bwd->connect();
        anglecock_il_bwd->open();
    }
    else
    {
        anglecock_il_bwd->close();
    }

    // Состояние рукавов и концевых кранов магистрали тормозных цилиндров
    const bool bc_fwd_linked = hose_bc_fwd->isLinked();
    if (bc_fwd_linked)
    {
        hose_bc_fwd->connect();
        anglecock_bc_fwd->open();
    }
    else
    {
        anglecock_bc_fwd->close();
    }

    const bool bc_bwd_linked = hose_bc_bwd->isLinked();
    if (bc_bwd_linked)
    {
        hose_bc_bwd->connect();
        anglecock_bc_bwd->open();
    }
    else
    {
        anglecock_bc_bwd->close();
    }

    // Состояние рукавов и концевых кранов питательной магистрали
    const bool fl_fwd_linked = hose_fl_fwd->isLinked();
    if (fl_fwd_linked)
    {
        hose_fl_fwd->connect();
        anglecock_fl_fwd->open();
    }
    else
    {
        anglecock_fl_fwd->close();
    }

    const bool fl_bwd_linked = hose_fl_bwd->isLinked();
    if (fl_bwd_linked)
    {
        hose_fl_bwd->connect();
        anglecock_fl_bwd->open();
    }
    else
    {
        anglecock_fl_bwd->close();
    }

    // Состояние рукавов и концевых кранов тормозной магистрали
    const bool bp_fwd_linked = hose_bp_fwd->isLinked();
    if (bp_fwd_linked)
    {
        hose_bp_fwd->connect();
        anglecock_bp_fwd->open();
    }
    else
    {
        anglecock_bp_fwd->close();
    }

    const bool bp_bwd_linked = hose_bp_bwd->isLinked();
    if (bp_bwd_linked)
    {
        hose_bp_bwd->connect();
        anglecock_bp_bwd->open();
    }
    else
    {
        anglecock_bp_bwd->close();
    }

    // После формирования состава публикуем именно установленную уставку.
    // isOpened() отражает физическое положение, которое ещё может не отработать.
    if (native_controls_ready)
    {
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_BP_FWD, bp_fwd_linked ? 1.0f : 0.0f);
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_BP_BWD, bp_bwd_linked ? 1.0f : 0.0f);
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_FL_FWD, fl_fwd_linked ? 1.0f : 0.0f);
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_FL_BWD, fl_bwd_linked ? 1.0f : 0.0f);
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_BC_FWD, bc_fwd_linked ? 1.0f : 0.0f);
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_BC_BWD, bc_bwd_linked ? 1.0f : 0.0f);
        initClientInputSignal(COMMON, CTRL_ANGLECOCK_IL_BWD, il_bwd_linked ? 1.0f : 0.0f);
    }
}
