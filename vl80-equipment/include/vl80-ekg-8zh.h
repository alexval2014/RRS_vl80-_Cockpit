#ifndef VL80_EKG_8ZH_H
#define VL80_EKG_8ZH_H

#include <device.h>
#include <timer.h>

#include <array>
#include <cstdint>

class VL80EKG8Zh : public Device
{
public:
    VL80EKG8Zh(QObject *parent = nullptr);
    ~VL80EKG8Zh() override = default;

    enum Contact : size_t
    {
        CONTACT_A = 0,
        CONTACT_B,
        CONTACT_V,
        CONTACT_G,

        CONTACT_11,
        CONTACT_12,
        CONTACT_22,
        CONTACT_13,
        CONTACT_23,
        CONTACT_14,
        CONTACT_24,
        CONTACT_10,
        CONTACT_20,

        CONTACT_15,
        CONTACT_16,
        CONTACT_26,
        CONTACT_17,
        CONTACT_27,
        CONTACT_18,
        CONTACT_28,
        CONTACT_30,
        CONTACT_40,

        CONTACT_9,
        CONTACT_19,
        CONTACT_21,
        CONTACT_31,
        CONTACT_32,
        CONTACT_33,
        CONTACT_29,
        CONTACT_39,
        CONTACT_25,
        CONTACT_35,
        CONTACT_36,
        CONTACT_37,

        CONTACTS_NUM
    };

    enum PRA_Mode
    {
        PRA_BYPASSED = 0,
        PRA_CURRENT_DIVIDER = 1,
        PRA_VOLTAGE_DIVIDER = 2,
        PRA_COMMUTATION = 3
    };

    enum WindingMode
    {
        WINDING_ZERO = 0,
        WINDING_OPPOSED = -1,
        WINDING_TRANSITION = 2,
        WINDING_AGREED = 1
    };

    enum CommutationPhase
    {
        COMM_STABLE = 0,
        COMM_ARC_OPEN = 1,
        COMM_SWITCH_CONTACTS = 2
    };

    void enable(bool value) { enabled = value; }
    void setKMMainPosition(int pos) { km_main_pos = pos; }

    void setDriveStuckFault(bool value) { drive_stuck_fault = value; }
    bool isMotionRequested() const { return dir != 0; }
    // Discrete drive activity, not a measured motor RPM.
    bool isDriveMoving() const { return dir != 0 && !drive_stuck_fault && comm_timer.isStarted(); }

    int getMechanicalPosition() const { return mech_pos; }
    int getElectricalPosition() const;
    float getSelsynPosition() const;

    bool isTransitionPosition() const;
    bool isRunningPosition() const;
    bool isZeroPosition() const { return mech_pos == 0; }
    bool isLKAllowed() const { return mech_pos == 0 && comm_phase == COMM_STABLE; }
    bool isReady() const { return ready; }

    bool getContactState(size_t idx) const;
    size_t getClosedContactCount() const;

    WindingMode getWindingMode() const;
    PRA_Mode getPRAModeLeft() const;
    PRA_Mode getPRAModeRight() const;

    double getNominalBranchVoltageLeft() const;
    double getNominalBranchVoltageRight() const;

    CommutationPhase getCommutationPhase() const { return comm_phase; }
    int getOpenedArcContact() const { return opened_arc_contact; }

    static const char *getContactName(size_t idx);
    static const char *getMechanicalPositionName(int idx);

    enum
    {
        NUM_SOUNDS = 2,
        CHANGE_POS_ONE_SOUND = 0,
        CHANGE_POS_AUTO_SOUND = 1
    };

    sound_state_t getSoundState(size_t idx = CHANGE_POS_ONE_SOUND) const override;
    float getSoundSignal(size_t idx = CHANGE_POS_ONE_SOUND) const override;

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void stepDiscrete(double t, double dt) override;
    void load_config(CfgReader &cfg) override;

private slots:
    void slotCommutationStep();

private:
    // 0, П1, 1..17, П2..П5, 18..33 = 39 mechanical states.
    static constexpr int NUM_MECH_POS = 39;

    int mech_pos = 0;
    int pending_mech_pos = 0;
    int km_main_pos = 1;
    int dir = 0;

    bool enabled = false;
    bool drive_stuck_fault = false;
    bool ready = false;
    bool auto_mode = false;
    bool arm_start = false;
    bool arm_off = false;

    double step_time = 0.70;
    Timer comm_timer;

    CommutationPhase comm_phase = COMM_STABLE;
    int opened_arc_contact = -1;

    std::array<bool, CONTACTS_NUM> contacts = {};
    std::array<sound_state_t, NUM_SOUNDS> sounds;

    bool isFixedPosition(int idx) const;
    void startMotion(int direction, bool automatic);
    void stopMotion();
    void processKM();

    std::array<bool, CONTACTS_NUM> buildStableContacts(int idx) const;
    void applyStableContacts(int idx);
    void applyPSPattern(int electrical_pattern,
                        std::array<bool, CONTACTS_NUM> &state) const;

    int arcContactForTransition(int from_idx, int to_idx) const;
    int voltageStateIndex() const;

    double branchVoltageForState(int idx, bool left) const;
    PRA_Mode praModeForState(int idx, bool left) const;
};

#endif // VL80_EKG_8ZH_H
