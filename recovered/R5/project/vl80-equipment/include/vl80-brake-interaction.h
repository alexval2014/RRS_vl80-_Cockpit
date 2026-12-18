#ifndef VL80_BRAKE_INTERACTION_H
#define VL80_BRAKE_INTERACTION_H

#include <device.h>

#include <cstdint>

class VL80BrakeInteraction : public Device
{
public:
    VL80BrakeInteraction(QObject *parent = nullptr);
    ~VL80BrakeInteraction() override = default;

    enum DisableReason : std::uint32_t
    {
        DISABLE_NONE        = 0,
        DISABLE_VUP1_BP     = 1u << 0,
        DISABLE_VUP2_BC     = 1u << 1,
        DISABLE_ELECTRICAL  = 1u << 2,
        DISABLE_EMERGENCY   = 1u << 3,
        DISABLE_SUBSTITUTION= 1u << 4
    };

    void setBrakePipePressure(double value)
    {
        bp_pressure = value;
    }

    void setBrakeCylinderPressure(double value)
    {
        bc_pressure = value;
    }

    void setRheostaticRequested(bool value)
    {
        rheostatic_requested = value;
    }

    void setRheostaticActive(bool value)
    {
        rheostatic_active = value;
    }

    void setElectricalSubstitutionRequest(bool value)
    {
        electrical_substitution_request = value;
    }

    void setEmergencyRequest(bool value)
    {
        emergency_request = value;
    }

    void setBrakeCommandZero(bool value)
    {
        brake_command_zero = value;
    }

    /// Синхронная оценка ВУП1/ВУП2, КЭБ и клапана замещения.
    void evaluate();

    /// Суммарный поток от КЭБ/ЭПВ1 в импульсную магистраль.
    /// p_il и p_fl — МПа.
    double calculateImpulseLineFlow(double p_il, double p_fl);

    bool isVUP1Closed() const
    {
        return vup1_closed;
    }

    bool isVUP2Closed() const
    {
        return vup2_closed;
    }

    bool isRheostaticPneumaticInterlockOK() const
    {
        return vup1_closed &&
               vup2_closed &&
               !substitution_latched &&
               !emergency_request;
    }

    bool isKEBEnergized() const
    {
        return keb_energized;
    }

    bool isEPV1Energized() const
    {
        return epv1_energized;
    }

    bool isAirDistributorBlocked() const
    {
        // КЭБ перекрывает ВР при исправном РТ.
        // При замещении 3ПК переключает ИМ на ЭПВ1.
        return keb_energized || epv1_energized;
    }

    bool isSubstitutionLatched() const
    {
        return substitution_latched;
    }

    bool isRecoveryArmed() const
    {
        return recovery_armed;
    }

    bool isReapplyAllowed() const
    {
        return vup1_closed &&
               vup2_closed &&
               !substitution_latched &&
               !emergency_request &&
               !electrical_substitution_request;
    }

    double getSubstitutionTargetPressure() const
    {
        return substitution_target_pressure;
    }

    double getLastFillFlow() const
    {
        return last_fill_flow;
    }

    double getLastVentFlow() const
    {
        return last_vent_flow;
    }

    std::uint32_t getDisableReasonMask() const
    {
        return disable_reason_mask;
    }

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    double bp_pressure = 0.0;
    double bc_pressure = 0.0;

    bool rheostatic_requested = false;
    bool rheostatic_active = false;
    bool electrical_substitution_request = false;
    bool emergency_request = false;
    bool brake_command_zero = true;

    bool vup1_closed = true;
    bool vup2_closed = true;

    bool substitution_latched = false;
    bool recovery_armed = false;

    bool keb_energized = false;
    bool epv1_energized = false;

    std::uint32_t disable_reason_mask = DISABLE_NONE;

    /// ВУП1: падение ТМ 2.7–2.9 кгс/см².
    /// Раздельные trip/reset — численный гистерезис модели.
    double vup1_trip_pressure = 0.275;
    double vup1_reset_pressure = 0.290;

    /// ВУП2: отключение РТ при 1.3–1.5 кгс/см² в ТЦ,
    /// восстановление при 0.5 кгс/см².
    double vup2_trip_pressure = 0.140;
    double vup2_reset_pressure = 0.050;

    /// ЭПВ1/клапан замещения: 1.5–1.8 кгс/см².
    double substitution_target_pressure = 0.165;

    /// Коэффициенты потоков — параметры симуляции, не паспортные.
    double substitution_fill_coeff = 4.0e-3;
    double keb_vent_coeff = 3.0e-3;

    double last_fill_flow = 0.0;
    double last_vent_flow = 0.0;

    void updatePressureSwitches();
    void updateSubstitutionLatch();
    void updateLogic();
};

#endif // VL80_BRAKE_INTERACTION_H
