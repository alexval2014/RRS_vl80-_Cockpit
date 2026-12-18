#ifndef VL80_FAULT_MODEL_H
#define VL80_FAULT_MODEL_H

#include <device.h>

#include <array>
#include <bitset>
#include <cstdint>

class VL80FaultModel : public Device
{
public:
    VL80FaultModel(QObject *parent = nullptr);
    ~VL80FaultModel() override = default;

    enum Fault : size_t
    {
        FAULT_MV1_FAIL = 0,
        FAULT_MV2_FAIL,
        FAULT_MV3_FAIL,
        FAULT_MV4_FAIL,
        FAULT_PHASE_SPLITTER_FAIL,
        FAULT_OIL_PUMP_FAIL,

        FAULT_VU61_ARM_OPEN,
        FAULT_VU61_ARM_SHORT,
        FAULT_VU62_ARM_OPEN,
        FAULT_VU62_ARM_SHORT,

        FAULT_MAIN_POWER_GROUND,
        FAULT_EKG_DRIVE_STUCK,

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

        FAULT_TED1_GROUND,
        FAULT_TED2_GROUND,
        FAULT_TED3_GROUND,
        FAULT_TED4_GROUND,

        FAULT_K46_FAIL_OPEN,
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
        FAULT_R14_SHORT,

        FAULT_AUX_WINDING_SHORT,
        FAULT_AUX_GROUND,
        FAULT_TRANSFORMER_PRIMARY_SHORT,
        FAULT_GV_FAIL_TO_CLOSE,

        FAULTS_NUM
    };

    static constexpr int FIRST_EXTERNAL_ID = 6801;

    static int externalId(Fault fault)
    {
        return FIRST_EXTERNAL_ID +
               static_cast<int>(fault);
    }

    static int faultFromExternalId(int external_id)
    {
        const int idx =
            external_id -
            FIRST_EXTERNAL_ID;

        return ((idx >= 0) &&
                (idx < static_cast<int>(FAULTS_NUM)))
            ? idx
            : -1;
    }

    static const char *faultName(Fault fault);

    void setInjectedFault(Fault fault, bool value);
    bool setInjectedFaultByExternalId(int external_id, bool value);

    bool isFault(Fault fault) const
    {
        return (fault < FAULTS_NUM)
            ? injected_faults.test(
                static_cast<size_t>(fault))
            : false;
    }

    bool isFaultByExternalId(int external_id) const;

    size_t getActiveFaultCount() const
    {
        return injected_faults.count();
    }

    bool isAnyFault() const
    {
        return injected_faults.any();
    }

    std::uint16_t getFaultWord(size_t word_idx) const;

    // Inputs for the real EKG time-relay 204 model.
    void setEKGTransitionState(bool transition)
    {
        ekg_transition = transition;
    }

    void setEKGMotionRequested(bool requested)
    {
        ekg_motion_requested = requested;
    }

    void setResetCommand(bool value)
    {
        reset_command = value;
    }

    bool isEKG204Trip() const
    {
        return ekg204_trip_latched;
    }

    double getEKGTransitionTime() const
    {
        return ekg_transition_time;
    }

    /// Diagnostic only in 6.8.1. The relay-204 trip remains fault-driven;
    /// this reports the real EKG mechanical/commutation transition state.
    bool isEKGTransitionActive() const
    {
        return ekg_transition;
    }

    // Existing protection chains receive real fault causes from 6.8.
    double getBRDDifferentialCurrent(size_t vu_idx) const;

    bool isGroundFaultDetected() const
    {
        return isFault(FAULT_MAIN_POWER_GROUND) ||
               isFault(FAULT_TED1_GROUND) ||
               isFault(FAULT_TED2_GROUND) ||
               isFault(FAULT_TED3_GROUND) ||
               isFault(FAULT_TED4_GROUND);
    }

    double getAuxWindingFaultCurrentA() const
    {
        return isFault(FAULT_AUX_WINDING_SHORT)
            ? aux_winding_short_current_a
            : 0.0;
    }

    bool isAuxGroundDetected() const
    {
        return isFault(FAULT_AUX_GROUND);
    }

    double getPrimaryCurrentFloorA() const
    {
        return isFault(FAULT_TRANSFORMER_PRIMARY_SHORT)
            ? transformer_primary_short_current_a
            : 0.0;
    }

    bool isCoolingFault() const;

    bool isTractionDegraded() const;
    bool isRheostaticBrakeDegraded() const;

    bool hasWeldedPowerContactor() const;

    bool isFanFailed(size_t idx) const;
    bool isPhaseSplitterFailed() const
    {
        return isFault(FAULT_PHASE_SPLITTER_FAIL);
    }

    bool isOilPumpFailed() const
    {
        return isFault(FAULT_OIL_PUMP_FAIL);
    }

    bool isGVFailedToClose() const
    {
        return isFault(FAULT_GV_FAIL_TO_CLOSE);
    }

    /// Fault application for 31..34, which are logical contactors in 6.5.
    bool applyLowSpeedContactorFault(size_t idx,
                                     bool requested_state) const;

    double getBRDFaultCurrentA() const
    {
        return brd_short_fault_current_a;
    }

    double getEKG204TripTimeS() const
    {
        return ekg204_trip_time_s;
    }

    void step(double t, double dt) override;

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    std::bitset<64> injected_faults;

    bool ekg_transition = false;
    bool ekg_motion_requested = false;
    bool reset_command = false;

    double ekg_transition_time = 0.0;
    double ekg204_trip_time_s = 2.5;
    bool ekg204_trip_latched = false;

    /// Model current used to excite the already existing BRD protection.
    double brd_short_fault_current_a = 700.0;

    /// Model current representing a severe own-needs winding short.
    double aux_winding_short_current_a = 3700.0;

    /// Model primary current representing a severe primary-side short.
    double transformer_primary_short_current_a = 300.0;

    void clearExclusiveFault(Fault enabled_fault);
};

#endif // VL80_FAULT_MODEL_H
