#include "vl80-ekg-8zh.h"
#include "km-84.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr double U_POS1 = 58.0;
constexpr double U_HALF_STEP = 72.5;
constexpr double U_POS17 = 638.0;

const std::array<const char *, VL80EKG8Zh::CONTACTS_NUM> CONTACT_NAMES =
{
    "A", "B", "V", "G",
    "11", "12", "22", "13", "23", "14", "24", "10", "20",
    "15", "16", "26", "17", "27", "18", "28", "30", "40",
    "9", "19", "21", "31", "32", "33", "29", "39", "25", "35", "36", "37"
};

const std::array<const char *, 39> POSITION_NAMES =
{
    "0", "P1",
    "1", "2", "3", "4", "5", "6", "7", "8", "9",
    "10", "11", "12", "13", "14", "15", "16", "17",
    "P2", "P3", "P4", "P5",
    "18", "19", "20", "21", "22", "23", "24", "25",
    "26", "27", "28", "29", "30", "31", "32", "33"
};

constexpr std::array<int, 5> LEFT_MAIN =
{
    VL80EKG8Zh::CONTACT_11,
    VL80EKG8Zh::CONTACT_12,
    VL80EKG8Zh::CONTACT_13,
    VL80EKG8Zh::CONTACT_14,
    VL80EKG8Zh::CONTACT_10
};

constexpr std::array<int, 5> LEFT_AUX =
{
    -1,
    VL80EKG8Zh::CONTACT_22,
    VL80EKG8Zh::CONTACT_23,
    VL80EKG8Zh::CONTACT_24,
    VL80EKG8Zh::CONTACT_20
};

constexpr std::array<int, 5> RIGHT_MAIN =
{
    VL80EKG8Zh::CONTACT_15,
    VL80EKG8Zh::CONTACT_16,
    VL80EKG8Zh::CONTACT_17,
    VL80EKG8Zh::CONTACT_18,
    VL80EKG8Zh::CONTACT_30
};

constexpr std::array<int, 5> RIGHT_AUX =
{
    -1,
    VL80EKG8Zh::CONTACT_26,
    VL80EKG8Zh::CONTACT_27,
    VL80EKG8Zh::CONTACT_28,
    VL80EKG8Zh::CONTACT_40
};

void setContact(std::array<bool, VL80EKG8Zh::CONTACTS_NUM> &state,
                int idx,
                bool value = true)
{
    if ((idx >= 0) &&
        (idx < static_cast<int>(VL80EKG8Zh::CONTACTS_NUM)))
    {
        state[static_cast<size_t>(idx)] = value;
    }
}

void setLeftRunGroup(std::array<bool, VL80EKG8Zh::CONTACTS_NUM> &state,
                     int group,
                     bool value = true)
{
    setContact(state, LEFT_MAIN[group], value);
    if (LEFT_AUX[group] >= 0)
        setContact(state, LEFT_AUX[group], value);
}

void setRightRunGroup(std::array<bool, VL80EKG8Zh::CONTACTS_NUM> &state,
                      int group,
                      bool value = true)
{
    setContact(state, RIGHT_MAIN[group], value);
    if (RIGHT_AUX[group] >= 0)
        setContact(state, RIGHT_AUX[group], value);
}
}

VL80EKG8Zh::VL80EKG8Zh(QObject *parent)
    : Device(parent)
{
    connect(&comm_timer, &Timer::process,
            this, &VL80EKG8Zh::slotCommutationStep);

    std::fill(sounds.begin(), sounds.end(), sound_state_t());

    applyStableContacts(0);
}

const char *VL80EKG8Zh::getContactName(size_t idx)
{
    if (idx < CONTACT_NAMES.size())
        return CONTACT_NAMES[idx];

    return "?";
}

const char *VL80EKG8Zh::getMechanicalPositionName(int idx)
{
    if ((idx >= 0) && (idx < static_cast<int>(POSITION_NAMES.size())))
        return POSITION_NAMES[static_cast<size_t>(idx)];

    return "?";
}

int VL80EKG8Zh::getElectricalPosition() const
{
    if (mech_pos <= 1)
        return 0;

    if (mech_pos <= 18)
        return mech_pos - 1;

    if (mech_pos <= 22)
        return 17;

    return mech_pos - 5;
}

float VL80EKG8Zh::getSelsynPosition() const
{
    return static_cast<float>(mech_pos) /
           static_cast<float>(NUM_MECH_POS - 1);
}

bool VL80EKG8Zh::isTransitionPosition() const
{
    if (comm_phase != COMM_STABLE)
        return true;

    return (mech_pos == 1) ||
           ((mech_pos >= 19) && (mech_pos <= 22));
}

bool VL80EKG8Zh::isRunningPosition() const
{
    if (isTransitionPosition())
        return false;

    const int p = getElectricalPosition();

    return (p == 1)  || (p == 5)  || (p == 9)  ||
           (p == 13) || (p == 17) || (p == 21) ||
           (p == 25) || (p == 29) || (p == 33);
}

bool VL80EKG8Zh::getContactState(size_t idx) const
{
    return (idx < contacts.size()) ? contacts[idx] : false;
}

size_t VL80EKG8Zh::getClosedContactCount() const
{
    return static_cast<size_t>(
        std::count(contacts.begin(), contacts.end(), true));
}

VL80EKG8Zh::WindingMode VL80EKG8Zh::getWindingMode() const
{
    const int idx = voltageStateIndex();

    if (idx <= 0)
        return WINDING_ZERO;

    if (idx == 1)
        return WINDING_TRANSITION;

    if ((idx >= 2) && (idx <= 18))
        return WINDING_OPPOSED;

    if ((idx >= 19) && (idx <= 22))
        return WINDING_TRANSITION;

    return WINDING_AGREED;
}

VL80EKG8Zh::PRA_Mode VL80EKG8Zh::getPRAModeLeft() const
{
    if (comm_phase != COMM_STABLE)
        return PRA_COMMUTATION;

    return praModeForState(mech_pos, true);
}

VL80EKG8Zh::PRA_Mode VL80EKG8Zh::getPRAModeRight() const
{
    if (comm_phase != COMM_STABLE)
        return PRA_COMMUTATION;

    return praModeForState(mech_pos, false);
}

double VL80EKG8Zh::getNominalBranchVoltageLeft() const
{
    return branchVoltageForState(voltageStateIndex(), true);
}

double VL80EKG8Zh::getNominalBranchVoltageRight() const
{
    return branchVoltageForState(voltageStateIndex(), false);
}

sound_state_t VL80EKG8Zh::getSoundState(size_t idx) const
{
    if (idx < sounds.size())
        return sounds[idx];

    return Device::getSoundState();
}

float VL80EKG8Zh::getSoundSignal(size_t idx) const
{
    if (idx < sounds.size())
        return sounds[idx].createSoundSignal();

    return Device::getSoundSignal();
}

bool VL80EKG8Zh::isFixedPosition(int idx) const
{
    return (idx >= 0) &&
           (idx < NUM_MECH_POS) &&
           (idx != 1) &&
           !((idx >= 19) && (idx <= 22));
}

void VL80EKG8Zh::startMotion(int direction, bool automatic)
{
    dir = std::clamp(direction, -1, 1);
    auto_mode = automatic;

    if ((dir != 0) && !comm_timer.isStarted())
        comm_timer.start();
}

void VL80EKG8Zh::stopMotion()
{
    comm_timer.stop();
    dir = 0;
    auto_mode = false;

    // Никогда не оставляем ЭКГ "зависшим" с открытым
    // дугогасительным контактором после внешнего запрета.
    if (comm_phase != COMM_STABLE)
    {
        comm_phase = COMM_STABLE;
        opened_arc_contact = -1;
        pending_mech_pos = mech_pos;
        applyStableContacts(mech_pos);
    }
}

void VL80EKG8Zh::processKM()
{
    if (km_main_pos == POS_0)
    {
        if (mech_pos != 0)
            startMotion(-1, true);
        else
            stopMotion();

        arm_start = false;
        arm_off = false;
        return;
    }

    if (km_main_pos == POS_FP)
    {
        arm_start = true;
        stopMotion();
        return;
    }

    if ((km_main_pos == POS_RP) && arm_start)
    {
        arm_start = false;
        startMotion(+1, false);
        return;
    }

    if (km_main_pos == POS_FV)
    {
        arm_off = true;
        stopMotion();
        return;
    }

    if ((km_main_pos == POS_RV) && arm_off)
    {
        arm_off = false;
        startMotion(-1, false);
        return;
    }

    if (km_main_pos == POS_AP)
    {
        startMotion(+1, true);
        return;
    }

    if (km_main_pos == POS_AV)
    {
        startMotion(-1, true);
        return;
    }
}

void VL80EKG8Zh::preStep(state_vector_t &Y, double t)
{
    (void)Y;
    (void)t;

    if (!enabled)
    {
        stopMotion();
        ready = false;
        return;
    }

    if (!ready)
    {
        ready = (km_main_pos == POS_0);
        return;
    }

    processKM();
}

void VL80EKG8Zh::ode_system(const state_vector_t &Y,
                            state_vector_t &dYdt,
                            double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80EKG8Zh::stepDiscrete(double t, double dt)
{
    // Fault 6812: электропривод ЭКГ не развивает движение.
    // Реле времени 204 моделируется fault-моделью и отключает ГВ
    // при затянувшемся переходе/команде движения.
    if (drive_stuck_fault && (dir != 0))
        return;

    comm_timer.step(t, dt);
}

void VL80EKG8Zh::load_config(CfgReader &cfg)
{
    cfg.getDouble("Device", "StepTime", step_time);

    // Один полный переход между соседними механическими положениями:
    // 1) открыть А/Б/В/Г;
    // 2) переключить бездуговые контакторы;
    // 3) вновь замкнуть А/Б/В/Г.
    comm_timer.setTimeout(step_time / 3.0);
}

void VL80EKG8Zh::applyPSPattern(
    int p,
    std::array<bool, CONTACTS_NUM> &state) const
{
    p = std::clamp(p, 1, 17);

    const int group = (p - 1) / 4;
    const int phase = (p - 1) % 4;

    setLeftRunGroup(state, group, true);
    setRightRunGroup(state, group, true);

    if (phase == 0)
        return;

    const int next_group = std::min(group + 1, 4);

    // 1-й полушаг: второе плечо ПРА левой полуобмотки
    // подключается к следующему отводу.
    if (LEFT_AUX[next_group] >= 0)
        setContact(state, LEFT_AUX[next_group], true);

    // 2-й полушаг: аналогичная коммутация правой полуобмотки.
    if ((phase >= 2) && (RIGHT_AUX[next_group] >= 0))
        setContact(state, RIGHT_AUX[next_group], true);

    // 3-й полушаг: левое плечо полностью переходит
    // на новую фиксированную ступень.
    if (phase >= 3)
    {
        setLeftRunGroup(state, group, false);
        setLeftRunGroup(state, next_group, true);
    }
}

std::array<bool, VL80EKG8Zh::CONTACTS_NUM>
VL80EKG8Zh::buildStableContacts(int idx) const
{
    std::array<bool, CONTACTS_NUM> state = {};

    // На устойчивом механическом положении все четыре
    // дугогасительных контактора замкнуты.
    state[CONTACT_A] = true;
    state[CONTACT_B] = true;
    state[CONTACT_V] = true;
    state[CONTACT_G] = true;

    if (idx == 0)
    {
        // Нулевая позиция: 30, 32, 33.
        state[CONTACT_30] = true;
        state[CONTACT_32] = true;
        state[CONTACT_33] = true;
        return state;
    }

    if (idx == 1) // П1
    {
        state[CONTACT_11] = true;
        state[CONTACT_32] = true;
        state[CONTACT_33] = true;
        return state;
    }

    // Электрические позиции 1..17.
    if ((idx >= 2) && (idx <= 18))
    {
        applyPSPattern(idx - 1, state);

        state[CONTACT_32] = true;
        state[CONTACT_33] = true;
        state[CONTACT_36] = true;
        state[CONTACT_37] = true;

        return state;
    }

    // П2
    if (idx == 19)
    {
        state[CONTACT_10] = true;
        state[CONTACT_30] = true;
        state[CONTACT_40] = true;

        state[CONTACT_21] = true;
        state[CONTACT_31] = true;
        state[CONTACT_32] = true;
        state[CONTACT_33] = true;
        state[CONTACT_36] = true;
        state[CONTACT_37] = true;

        return state;
    }

    // П3
    if (idx == 20)
    {
        state[CONTACT_30] = true;

        state[CONTACT_21] = true;
        state[CONTACT_31] = true;
        state[CONTACT_25] = true;
        state[CONTACT_35] = true;
        state[CONTACT_36] = true;
        state[CONTACT_37] = true;

        return state;
    }

    // П4
    if (idx == 21)
    {
        state[CONTACT_11] = true;

        state[CONTACT_9] = true;
        state[CONTACT_19] = true;
        state[CONTACT_21] = true;
        state[CONTACT_31] = true;
        state[CONTACT_25] = true;
        state[CONTACT_35] = true;

        return state;
    }

    // П5
    if (idx == 22)
    {
        state[CONTACT_11] = true;
        state[CONTACT_15] = true;

        state[CONTACT_9] = true;
        state[CONTACT_19] = true;
        state[CONTACT_29] = true;
        state[CONTACT_39] = true;
        state[CONTACT_25] = true;
        state[CONTACT_31] = true;
        state[CONTACT_35] = true;

        return state;
    }

    // Электрические позиции 18..33.
    const int p = idx - 5;

    // После П5 переключатель ступеней повторяет цикл 2..17.
    // 18-я позиция эквивалентна PS-паттерну позиции 2.
    applyPSPattern(p - 16, state);

    state[CONTACT_9] = true;
    state[CONTACT_19] = true;
    state[CONTACT_29] = true;
    state[CONTACT_39] = true;

    // На 18-й позиции контакт 35 ещё остаётся замкнут,
    // на 19-й окончательно выключается.
    if (p == 18)
        state[CONTACT_35] = true;

    return state;
}

void VL80EKG8Zh::applyStableContacts(int idx)
{
    contacts = buildStableContacts(idx);
}

int VL80EKG8Zh::arcContactForTransition(int from_idx,
                                       int to_idx) const
{
    const int target =
        (to_idx > from_idx) ? to_idx : from_idx;

    if (target == 1)
        return CONTACT_A;   // 0 <-> П1

    if (target == 2)
        return CONTACT_G;   // П1 <-> 1

    if ((target >= 3) && (target <= 18))
    {
        static constexpr int seq[4] =
        {
            CONTACT_B,
            CONTACT_V,
            CONTACT_A,
            CONTACT_G
        };

        return seq[(target - 3) % 4];
    }

    if (target >= 19)
    {
        static constexpr int seq[4] =
        {
            CONTACT_B,
            CONTACT_V,
            CONTACT_A,
            CONTACT_G
        };

        return seq[(target - 19) % 4];
    }

    return CONTACT_A;
}

int VL80EKG8Zh::voltageStateIndex() const
{
    if (comm_phase == COMM_SWITCH_CONTACTS)
        return pending_mech_pos;

    return mech_pos;
}

double VL80EKG8Zh::branchVoltageForState(int idx,
                                        bool left) const
{
    if (idx <= 0)
        return 0.0;

    // П1: первая половина схемы уже подключена,
    // вторая завершает подключение при П1 -> 1.
    if (idx == 1)
        return left ? U_POS1 : 0.0;

    // 1..17: регулируемая и нерегулируемая обмотки встречно.
    if ((idx >= 2) && (idx <= 18))
    {
        const int p = idx - 1;
        const int n = p - 1;

        return U_POS1 +
               static_cast<double>(
                   left ? ((n + 1) / 2) : (n / 2)) *
               U_HALF_STEP;
    }

    // П2..П5: переключение ПО с встречного включения на согласное
    // без разрыва тока. До выхода на 18 напряжение остаётся
    // на уровне 17-й ходовой позиции.
    if ((idx >= 19) && (idx <= 22))
        return U_POS17;

    // 18..33: согласное включение обмоток.
    const int p = idx - 5;
    const int n = p - 17;

    return U_POS17 +
           static_cast<double>(
               left ? ((n + 1) / 2) : (n / 2)) *
           U_HALF_STEP;
}

VL80EKG8Zh::PRA_Mode VL80EKG8Zh::praModeForState(int idx,
                                                  bool left) const
{
    if (idx <= 0)
        return PRA_BYPASSED;

    if (idx == 1)
        return left ? PRA_COMMUTATION : PRA_BYPASSED;

    if ((idx >= 19) && (idx <= 22))
        return PRA_COMMUTATION;

    int p = 0;

    if ((idx >= 2) && (idx <= 18))
        p = idx - 1;
    else
        p = idx - 5;

    const int phase =
        (p <= 17)
        ? ((p - 1) % 4)
        : ((p - 17) % 4);

    switch (phase)
    {
    case 0:
        return PRA_CURRENT_DIVIDER;

    case 1:
        return left
            ? PRA_VOLTAGE_DIVIDER
            : PRA_CURRENT_DIVIDER;

    case 2:
        return PRA_VOLTAGE_DIVIDER;

    case 3:
        return left
            ? PRA_CURRENT_DIVIDER
            : PRA_VOLTAGE_DIVIDER;

    default:
        return PRA_CURRENT_DIVIDER;
    }
}

void VL80EKG8Zh::slotCommutationStep()
{
    if (dir == 0)
        return;

    // Фаза 1: сначала разрывается соответствующий контактор
    // с дугогашением А/Б/В/Г.
    if (comm_phase == COMM_STABLE)
    {
        pending_mech_pos =
            std::clamp(mech_pos + dir,
                       0,
                       NUM_MECH_POS - 1);

        if (pending_mech_pos == mech_pos)
        {
            stopMotion();
            return;
        }

        opened_arc_contact =
            arcContactForTransition(
                mech_pos,
                pending_mech_pos);

        contacts[static_cast<size_t>(
            opened_arc_contact)] = false;

        comm_phase = COMM_ARC_OPEN;
        return;
    }

    // Фаза 2: силовые контакторы ПС/ПО переключаются
    // только при разомкнутой соответствующей дугогасительной ветви.
    if (comm_phase == COMM_ARC_OPEN)
    {
        contacts =
            buildStableContacts(
                pending_mech_pos);

        contacts[static_cast<size_t>(
            opened_arc_contact)] = false;

        comm_phase =
            COMM_SWITCH_CONTACTS;

        return;
    }

    // Фаза 3: дугогасительный контактор вновь замыкается,
    // новая механическая позиция считается завершённой.
    mech_pos = pending_mech_pos;
    applyStableContacts(mech_pos);

    opened_arc_contact = -1;
    comm_phase = COMM_STABLE;

    if (auto_mode)
        sounds[CHANGE_POS_AUTO_SOUND].play();
    else
        sounds[CHANGE_POS_ONE_SOUND].play();

    if (!auto_mode && isFixedPosition(mech_pos))
    {
        stopMotion();
        return;
    }

    if (auto_mode &&
        ((mech_pos == 0) ||
         (mech_pos == NUM_MECH_POS - 1)))
    {
        stopMotion();
    }
}
