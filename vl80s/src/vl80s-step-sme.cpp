#include <vl80-controls.h>
#include    <vl80s.h>
#include    <vl80-sme-signals.h>
#include    <vl80-sme-transport.h>
#include    <automatic-train-stop.h>
#include    <QDebug>

// Снимок фактических устройств, а не названия XML или команд клиента.
// Сигнал запрета СМЕ может распространяться через несколько секций;
// он не идентифицирует уникального владельца кабины.
void VL80s::observeSafetyCab()
{
    const bool revers = km->isReversHandle();
    const bool lock_handle = brake_lock->isLockHandle();
    const bool lock_on = brake_lock->isStateOn();
    const bool key_present = epk->isKey();
    const bool key_on = epk->isKeyOn();
    // Сравнение совпадает с текущей блокировкой КМ-84.
    const bool inhibit_fwd = vl80_sme::connectedSignal(*sme_fwd, SME_NO_REVERS_HANDLE) == 1.0;
    const bool inhibit_bwd = vl80_sme::connectedSignal(*sme_bwd, SME_NO_REVERS_HANDLE) == 1.0;
    const bool connected_fwd = sme_fwd->isConnected();
    const bool connected_bwd = sme_bwd->isConnected();

    const int flags = (revers ? 1 : 0) | (lock_handle ? 2 : 0) |
        (lock_on ? 4 : 0) | (key_present ? 8 : 0) | (key_on ? 16 : 0) |
        (inhibit_fwd ? 32 : 0) | (inhibit_bwd ? 64 : 0) |
        (connected_fwd ? 128 : 0) | (connected_bwd ? 256 : 0);
    if (flags == safety_cab_last_flags)
        return;
    safety_cab_last_flags = flags;

    const bool remote_inhibit = inhibit_fwd || inhibit_bwd;
    // Ключ ЭПК и УБТ — независимые блокировки, не признаки владельца.
    const char *role = revers ? (remote_inhibit ? "CONFLICT" : "LOCAL_CANDIDATE")
                              : (remote_inhibit ? "REMOTE_INHIBIT" : "NO_LOCAL_OWNER");
    qInfo() << "VL80 KLUB cab diagnostic (pre-SME):" << static_cast<const void *>(this) << role
            << "revers=" << revers << "UBT_handle=" << lock_handle
            << "UBT_on=" << lock_on << "EPK_inserted=" << key_present
            << "EPK_on=" << key_on << "SME_inhibit_fwd=" << inhibit_fwd
            << "SME_inhibit_bwd=" << inhibit_bwd
            << "SME_connected_fwd=" << connected_fwd
            << "SME_connected_bwd=" << connected_bwd;
}

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
void VL80s::stepSME(double t, double dt)
{
    // Только при запрошенной комплектации KLUB-U. В CLASSIC новых сообщений нет.
    // Диагностика выполняется до возможного принудительного снятия реверса.
    if (safety_equipment == SafetyEquipment::KlubU)
        observeSafetyCab();

    // Опрос количества секций в СМЕ
    sme_fwd->setSignal(SME_NUM_SECTIONS, vl80_sme::connectedSignal(*sme_bwd, SME_NUM_SECTIONS) + 1.0);
    sme_bwd->setSignal(SME_NUM_SECTIONS, vl80_sme::connectedSignal(*sme_fwd, SME_NUM_SECTIONS) + 1.0);

    if (km->isReversHandle())
    {
        // Запрет на включение реверсивки в других кабинах
        sme_fwd->setSignal(SME_NO_REVERS_HANDLE, 1.0);
        sme_bwd->setSignal(SME_NO_REVERS_HANDLE, 1.0);
    }
    else
    {
        // Пропускаем дальше запрет на включение реверсивки в других кабинах
        sme_fwd->setSignal(SME_NO_REVERS_HANDLE, vl80_sme::connectedSignal(*sme_bwd, SME_NO_REVERS_HANDLE));
        sme_bwd->setSignal(SME_NO_REVERS_HANDLE, vl80_sme::connectedSignal(*sme_fwd, SME_NO_REVERS_HANDLE));
    }

    // TODO // Добавить в движке возможность вставить / снять рукоятку УБТ
    // TODO // и сделать аналогичный запрет включать УБТ в других кабинах

    // TODO // всё остальное взаимодействие секций вл80

    // Цепи управления токоприемниками
    sme_bwd->setSignal(SME_E15_OUT, shield_223->getOutputVoltage(Shield_223::E15));
    sme_bwd->setSignal(SME_E16_OUT, shield_223->getOutputVoltage(Shield_223::E16));
    sme_bwd->setSignal(SME_E17_OUT, shield_223->getOutputVoltage(Shield_223::E17));
    sme_bwd->setSignal(SME_E35_OUT, panel_1->getOutputVoltage(Panel_1::E35_OUT));
    sme_bwd->setSignal(SME_E37_OUT, panel_1->getOutputVoltage(Panel_1::E28_OUT));

    double U_E30 = max(shield_223->getOutputVoltage(Shield_223::E16),
                       shield_223->getOutputSignal(Shield_223::E17));
    sme_bwd->setSignal(SME_E30_OUT, U_E30);

    // Этап 6: команда тяги ведущей секции
    updateTractionSME();
    updateAuxSME();
    updateBrakeSME();

    // Управление
    // Команда соединителя: 0 разъединить, 1 отпустить, 2 соединить.
    sme_fwd->setControl(nullptr);
    switch (hoseCommand(CTRL_SME_FWD))
    {
    case 0: sme_fwd->disconnect(); break;
    case 2: sme_fwd->connect(); break;
    default: break;
    }
    sme_fwd->step(t, dt);
    // Команда соединителя: 0 разъединить, 1 отпустить, 2 соединить.
    sme_bwd->setControl(nullptr);
    switch (hoseCommand(CTRL_SME_BWD))
    {
    case 0: sme_bwd->disconnect(); break;
    case 2: sme_bwd->connect(); break;
    default: break;
    }
    sme_bwd->step(t, dt);
}
