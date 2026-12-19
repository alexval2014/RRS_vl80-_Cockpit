#include "vl80-fault-model.h"

#include <algorithm>

namespace
{
const std::array<const char *,
                 VL80FaultModel::FAULTS_NUM> FAULT_NAMES =
{{
    "MV1_FAIL",
    "MV2_FAIL",
    "MV3_FAIL",
    "MV4_FAIL",
    "PHASE_SPLITTER_FAIL",
    "OIL_PUMP_FAIL",

    "VU61_ARM_OPEN",
    "VU61_ARM_SHORT",
    "VU62_ARM_OPEN",
    "VU62_ARM_SHORT",

    "MAIN_POWER_GROUND",
    "EKG_DRIVE_STUCK",

    "PRA_LEFT_OPEN",
    "PRA_RIGHT_OPEN",
    "PRA_LEFT_SHORT",
    "PRA_RIGHT_SHORT",

    "RS55_OPEN",
    "RS56_OPEN",
    "RS55_SHORT",
    "RS56_SHORT",

    "LK51_FAIL_OPEN",
    "LK52_FAIL_OPEN",
    "LK53_FAIL_OPEN",
    "LK54_FAIL_OPEN",

    "LK51_WELDED",
    "LK52_WELDED",
    "LK53_WELDED",
    "LK54_WELDED",

    "TED1_GROUND",
    "TED2_GROUND",
    "TED3_GROUND",
    "TED4_GROUND",

    "K46_FAIL_OPEN",
    "K47_FAIL_OPEN",
    "K46_WELDED",
    "K47_WELDED",

    "K31_FAIL_OPEN",
    "K32_FAIL_OPEN",
    "K33_FAIL_OPEN",
    "K34_FAIL_OPEN",

    "K31_WELDED",
    "K32_WELDED",
    "K33_WELDED",
    "K34_WELDED",

    "R11_OPEN",
    "R12_OPEN",
    "R13_OPEN",
    "R14_OPEN",

    "R11_SHORT",
    "R12_SHORT",
    "R13_SHORT",
    "R14_SHORT",

    "AUX_WINDING_SHORT",
    "AUX_GROUND",
    "TRANSFORMER_PRIMARY_SHORT",
    "GV_FAIL_TO_CLOSE"
}};
}

VL80FaultModel::VL80FaultModel(QObject *parent)
    : Device(parent)
{
}

const char *VL80FaultModel::faultName(Fault fault)
{
    const size_t idx =
        static_cast<size_t>(fault);

    return (idx < FAULT_NAMES.size())
        ? FAULT_NAMES[idx]
        : "UNKNOWN";
}

void VL80FaultModel::clearExclusiveFault(Fault enabled_fault)
{
    const auto clear =
        [this](Fault f)
    {
        injected_faults.reset(
            static_cast<size_t>(f));
    };

    switch (enabled_fault)
    {
    case FAULT_VU61_ARM_OPEN:
        clear(FAULT_VU61_ARM_SHORT);
        break;
    case FAULT_VU61_ARM_SHORT:
        clear(FAULT_VU61_ARM_OPEN);
        break;

    case FAULT_VU62_ARM_OPEN:
        clear(FAULT_VU62_ARM_SHORT);
        break;
    case FAULT_VU62_ARM_SHORT:
        clear(FAULT_VU62_ARM_OPEN);
        break;

    case FAULT_PRA_LEFT_OPEN:
        clear(FAULT_PRA_LEFT_SHORT);
        break;
    case FAULT_PRA_LEFT_SHORT:
        clear(FAULT_PRA_LEFT_OPEN);
        break;

    case FAULT_PRA_RIGHT_OPEN:
        clear(FAULT_PRA_RIGHT_SHORT);
        break;
    case FAULT_PRA_RIGHT_SHORT:
        clear(FAULT_PRA_RIGHT_OPEN);
        break;

    case FAULT_RS55_OPEN:
        clear(FAULT_RS55_SHORT);
        break;
    case FAULT_RS55_SHORT:
        clear(FAULT_RS55_OPEN);
        break;

    case FAULT_RS56_OPEN:
        clear(FAULT_RS56_SHORT);
        break;
    case FAULT_RS56_SHORT:
        clear(FAULT_RS56_OPEN);
        break;

    default:
        break;
    }

    // LK fail-open and welded-closed are mutually exclusive.
    if ((enabled_fault >= FAULT_LK51_FAIL_OPEN) &&
        (enabled_fault <= FAULT_LK54_FAIL_OPEN))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_LK51_FAIL_OPEN);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_LK51_WELDED) +
            offset));
    }

    if ((enabled_fault >= FAULT_LK51_WELDED) &&
        (enabled_fault <= FAULT_LK54_WELDED))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_LK51_WELDED);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_LK51_FAIL_OPEN) +
            offset));
    }

    if ((enabled_fault == FAULT_K46_FAIL_OPEN) ||
        (enabled_fault == FAULT_K47_FAIL_OPEN))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_K46_FAIL_OPEN);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_K46_WELDED) +
            offset));
    }

    if ((enabled_fault == FAULT_K46_WELDED) ||
        (enabled_fault == FAULT_K47_WELDED))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_K46_WELDED);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_K46_FAIL_OPEN) +
            offset));
    }

    if ((enabled_fault >= FAULT_K31_FAIL_OPEN) &&
        (enabled_fault <= FAULT_K34_FAIL_OPEN))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_K31_FAIL_OPEN);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_K31_WELDED) +
            offset));
    }

    if ((enabled_fault >= FAULT_K31_WELDED) &&
        (enabled_fault <= FAULT_K34_WELDED))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_K31_WELDED);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_K31_FAIL_OPEN) +
            offset));
    }

    if ((enabled_fault >= FAULT_R11_OPEN) &&
        (enabled_fault <= FAULT_R14_OPEN))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_R11_OPEN);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_R11_SHORT) +
            offset));
    }

    if ((enabled_fault >= FAULT_R11_SHORT) &&
        (enabled_fault <= FAULT_R14_SHORT))
    {
        const size_t offset =
            static_cast<size_t>(enabled_fault) -
            static_cast<size_t>(FAULT_R11_SHORT);

        clear(static_cast<Fault>(
            static_cast<size_t>(FAULT_R11_OPEN) +
            offset));
    }
}

void VL80FaultModel::setInjectedFault(Fault fault,
                                      bool value)
{
    if (fault >= FAULTS_NUM)
        return;

    if (value)
    {
        clearExclusiveFault(fault);
        injected_faults.set(
            static_cast<size_t>(fault));
    }
    else
    {
        injected_faults.reset(
            static_cast<size_t>(fault));
    }
}

bool VL80FaultModel::setInjectedFaultByExternalId(
    int external_id,
    bool value)
{
    const int idx =
        faultFromExternalId(external_id);

    if (idx < 0)
        return false;

    setInjectedFault(
        static_cast<Fault>(idx),
        value);

    return true;
}

bool VL80FaultModel::isFaultByExternalId(
    int external_id) const
{
    const int idx =
        faultFromExternalId(external_id);

    return (idx >= 0)
        ? isFault(static_cast<Fault>(idx))
        : false;
}

std::uint16_t VL80FaultModel::getFaultWord(
    size_t word_idx) const
{
    if (word_idx >= 4)
        return 0;

    std::uint16_t word = 0;

    for (size_t bit = 0; bit < 16; ++bit)
    {
        const size_t idx =
            word_idx * 16 + bit;

        if ((idx < static_cast<size_t>(FAULTS_NUM)) &&
            injected_faults.test(idx))
        {
            word |=
                static_cast<std::uint16_t>(
                    1u << bit);
        }
    }

    return word;
}

double VL80FaultModel::getBRDDifferentialCurrent(
    size_t vu_idx) const
{
    if (vu_idx == 0)
    {
        return isFault(FAULT_VU61_ARM_SHORT)
            ? brd_short_fault_current_a
            : 0.0;
    }

    if (vu_idx == 1)
    {
        return isFault(FAULT_VU62_ARM_SHORT)
            ? brd_short_fault_current_a
            : 0.0;
    }

    return 0.0;
}

bool VL80FaultModel::isFanFailed(size_t idx) const
{
    if (idx >= 4)
        return false;

    return isFault(
        static_cast<Fault>(
            static_cast<size_t>(
                FAULT_MV1_FAIL) +
            idx));
}

bool VL80FaultModel::isCoolingFault() const
{
    // 6.8.1: summary means degradation of the cooling/support chain,
    // not only an individual motor-fan failure. The phase splitter can
    // remove the three-phase auxiliary supply and the oil pump is a
    // direct part of transformer cooling.
    return isFault(FAULT_MV1_FAIL) ||
           isFault(FAULT_MV2_FAIL) ||
           isFault(FAULT_MV3_FAIL) ||
           isFault(FAULT_MV4_FAIL) ||
           isFault(FAULT_PHASE_SPLITTER_FAIL) ||
           isFault(FAULT_OIL_PUMP_FAIL);
}

bool VL80FaultModel::isTractionDegraded() const
{
    // 6.8.1: this summary must represent every injected fault that can
    // directly corrupt, interrupt or unsafely preserve the traction
    // power path. It is diagnostic only and does not create a new trip.
    for (Fault f :
         {FAULT_VU61_ARM_OPEN,
          FAULT_VU61_ARM_SHORT,
          FAULT_VU62_ARM_OPEN,
          FAULT_VU62_ARM_SHORT,
          FAULT_PRA_LEFT_OPEN,
          FAULT_PRA_RIGHT_OPEN,
          FAULT_PRA_LEFT_SHORT,
          FAULT_PRA_RIGHT_SHORT,
          FAULT_RS55_OPEN,
          FAULT_RS56_OPEN,
          FAULT_RS55_SHORT,
          FAULT_RS56_SHORT,
          FAULT_LK51_FAIL_OPEN,
          FAULT_LK52_FAIL_OPEN,
          FAULT_LK53_FAIL_OPEN,
          FAULT_LK54_FAIL_OPEN,
          FAULT_LK51_WELDED,
          FAULT_LK52_WELDED,
          FAULT_LK53_WELDED,
          FAULT_LK54_WELDED,
          FAULT_MAIN_POWER_GROUND,
          FAULT_TED1_GROUND,
          FAULT_TED2_GROUND,
          FAULT_TED3_GROUND,
          FAULT_TED4_GROUND,
          FAULT_EKG_DRIVE_STUCK,
          FAULT_AUX_WINDING_SHORT,
          FAULT_TRANSFORMER_PRIMARY_SHORT,
          FAULT_GV_FAIL_TO_CLOSE})
    {
        if (isFault(f))
            return true;
    }

    return false;
}

bool VL80FaultModel::isRheostaticBrakeDegraded() const
{
    // 6.8.1: welded contactors are degradation too. They can preserve
    // an unsafe RT topology even when the command requests opening.
    for (Fault f :
         {FAULT_K46_FAIL_OPEN,
          FAULT_K47_FAIL_OPEN,
          FAULT_K46_WELDED,
          FAULT_K47_WELDED,
          FAULT_K31_FAIL_OPEN,
          FAULT_K32_FAIL_OPEN,
          FAULT_K33_FAIL_OPEN,
          FAULT_K34_FAIL_OPEN,
          FAULT_K31_WELDED,
          FAULT_K32_WELDED,
          FAULT_K33_WELDED,
          FAULT_K34_WELDED,
          FAULT_R11_OPEN,
          FAULT_R12_OPEN,
          FAULT_R13_OPEN,
          FAULT_R14_OPEN,
          FAULT_R11_SHORT,
          FAULT_R12_SHORT,
          FAULT_R13_SHORT,
          FAULT_R14_SHORT})
    {
        if (isFault(f))
            return true;
    }

    return false;
}

bool VL80FaultModel::hasWeldedPowerContactor() const
{
    for (Fault f :
         {FAULT_LK51_WELDED,
          FAULT_LK52_WELDED,
          FAULT_LK53_WELDED,
          FAULT_LK54_WELDED,
          FAULT_K46_WELDED,
          FAULT_K47_WELDED,
          FAULT_K31_WELDED,
          FAULT_K32_WELDED,
          FAULT_K33_WELDED,
          FAULT_K34_WELDED})
    {
        if (isFault(f))
            return true;
    }

    return false;
}

bool VL80FaultModel::applyLowSpeedContactorFault(
    size_t idx,
    bool requested_state) const
{
    if (idx >= 4)
        return requested_state;

    const Fault fail_open =
        static_cast<Fault>(
            static_cast<size_t>(
                FAULT_K31_FAIL_OPEN) +
            idx);

    const Fault welded =
        static_cast<Fault>(
            static_cast<size_t>(
                FAULT_K31_WELDED) +
            idx);

    if (isFault(fail_open))
        return false;

    if (isFault(welded))
        return true;

    return requested_state;
}

void VL80FaultModel::step(double t,
                          double dt)
{
    (void)t;

    // Relay 204 must not trip during a normal multi-step EKG transition.
    // In 6.8 the prolonged-between-positions condition is created by the
    // injected drive-stuck fault: the drive command remains present while
    // the EKG mechanical state no longer advances.
    const bool dangerous_ekg_state =
        isFault(FAULT_EKG_DRIVE_STUCK) &&
        ekg_motion_requested;

    if (dangerous_ekg_state)
    {
        ekg_transition_time +=
            std::max(0.0, dt);

        if (ekg_transition_time >=
            ekg204_trip_time_s)
        {
            ekg204_trip_latched = true;
        }
    }
    else
    {
        ekg_transition_time = 0.0;
    }

    // Relay 204 is returned together with protection reset,
    // but only after the physical cause has disappeared.
    if (reset_command &&
        !dangerous_ekg_state)
    {
        ekg204_trip_latched = false;
    }

    reset_command = false;
}

void VL80FaultModel::preStep(state_vector_t &Y,
                             double t)
{
    (void)Y;
    (void)t;
}

void VL80FaultModel::ode_system(
    const state_vector_t &Y,
    state_vector_t &dYdt,
    double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80FaultModel::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(
        sec,
        "EKG204TripTimeS",
        ekg204_trip_time_s);

    cfg.getDouble(
        sec,
        "BRDShortFaultCurrentA",
        brd_short_fault_current_a);

    cfg.getDouble(
        sec,
        "AuxWindingShortCurrentA",
        aux_winding_short_current_a);

    cfg.getDouble(
        sec,
        "TransformerPrimaryShortCurrentA",
        transformer_primary_short_current_a);

    int word0 = 0;
    int word1 = 0;
    int word2 = 0;
    int word3 = 0;

    cfg.getInt(sec, "StartupFaultWord0", word0);
    cfg.getInt(sec, "StartupFaultWord1", word1);
    cfg.getInt(sec, "StartupFaultWord2", word2);
    cfg.getInt(sec, "StartupFaultWord3", word3);

    const std::array<int, 4> words =
        {word0, word1, word2, word3};

    for (size_t w = 0; w < words.size(); ++w)
    {
        for (size_t b = 0; b < 16; ++b)
        {
            const size_t idx =
                w * 16 + b;

            if (idx >=
                static_cast<size_t>(FAULTS_NUM))
                continue;

            if ((words[w] &
                 (1 << b)) != 0)
            {
                setInjectedFault(
                    static_cast<Fault>(idx),
                    true);
            }
        }
    }
}
