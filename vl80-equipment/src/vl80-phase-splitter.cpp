#include "vl80-phase-splitter.h"

#include <physics.h>

#include <algorithm>
#include <cmath>

VL80PhaseSplitter::VL80PhaseSplitter(QObject *parent)
    : Device(parent)
{
}

sound_state_t VL80PhaseSplitter::getSoundState(size_t idx) const
{
    (void)idx;
    return sound_state;
}

float VL80PhaseSplitter::getSoundSignal(size_t idx) const
{
    (void)idx;
    return sound_state.createSoundSignal();
}

void VL80PhaseSplitter::preStep(state_vector_t &Y, double t)
{
    (void)t;

    // Самоподхват пуска ФР: кратковременная команда запуска
    // оставляет ФР включённым до снятия "Вспомогательные машины",
    // ухода из нормального режима или потери питания.
    if (!aux_enabled || !normal_mode || (U_supply < U_min_start))
    {
        run_latch = false;
    }
    else if (start_command)
    {
        run_latch = true;
    }

    U_power = run_latch ? U_supply : 0.0;
    is_powered = U_power >= U_min_start;

    is_ready = is_powered && (Y[0] >= omega_ready);

    U_generated = std::max(0.0, k_eds * Y[0]);
    if (U_supply > 0.0)
        U_generated = std::min(U_generated, 1.10 * U_supply);

    sound_state.state = (Y[0] > 0.35 * omega0);
    sound_state.pitch = static_cast<float>(
        std::clamp(Y[0] / omega0, 0.0, 1.2));
}

void VL80PhaseSplitter::ode_system(const state_vector_t &Y,
                                   state_vector_t &dYdt,
                                   double t)
{
    (void)t;

    double s = 1.0 - Y[0] / omega0;

    // Защита от сингулярности формулы Клосса при s -> 0.
    if (std::abs(s) < 1.0e-4)
        s = (s < 0.0) ? -1.0e-4 : 1.0e-4;

    const double voltage_ratio =
        (U_nom > 0.0) ? U_power / U_nom : 0.0;

    const double M_maximal =
        Mmax * voltage_ratio * voltage_ratio;

    double Ma = 0.0;
    if (M_maximal > 0.0)
    {
        const double denominator =
            s / s_kr + s_kr / s;

        if (std::abs(denominator) > 1.0e-9)
            Ma = 2.0 * M_maximal / denominator;
    }

    const double Mr = Physics::fricForce(Mxx, Y[0]);
    dYdt[0] = (Ma - Mr) / J;
}

void VL80PhaseSplitter::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec, "Mmax", Mmax);
    cfg.getDouble(sec, "s_kr", s_kr);
    cfg.getDouble(sec, "U_nom", U_nom);
    cfg.getDouble(sec, "omega0", omega0);
    cfg.getDouble(sec, "Mxx", Mxx);
    cfg.getDouble(sec, "J", J);
    cfg.getDouble(sec, "omega_ready", omega_ready);
    cfg.getDouble(sec, "k_eds", k_eds);
    cfg.getDouble(sec, "U_min_start", U_min_start);
}
