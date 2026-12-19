#ifndef VL80_TRAC_TRANSFORMER_H
#define VL80_TRAC_TRANSFORMER_H

#include <device.h>

#include <array>
#include <cstddef>

/// Электрическая + теплогидравлическая модель тягового трансформатора ОДЦЭ-5000/25Б.
///
/// Этап 6.9A моделирует электрическую часть:
/// - сетевую обмотку 25 кВ;
/// - две тяговые полуобмотки;
/// - обмотку собственных нужд 406 В;
/// - падение напряжения под нагрузкой;
/// - ток холостого хода;
/// - потери в стали, меди и добавочные потери;
/// - влияние функциональных аварий этапа 6.8.
///
/// Этап 6.9B добавляет:
/// - раздельные тепловые узлы сетевой, двух тяговых и ОСН обмоток;
/// - магнитопровод;
/// - объём/верхний слой масла и радиаторный контур;
/// - фактическую подачу 4ТТ-63/10 и обдув МВ3/МВ4;
/// - двустороннюю связь T -> R(T) -> I^2R -> T.
class VL80TracTransformer : public Device
{
public:
    VL80TracTransformer(QObject *parent = nullptr);
    ~VL80TracTransformer() override = default;

    void setPrimaryVoltage(double value) { U_primary = value; }

    /// Номинальные ЭДС ветвей, определяемые фактической коммутацией ЭКГ-8Ж.
    void setEKGNominalBranchVoltages(double left,
                                     double right)
    {
        U_nominal_left = left;
        U_nominal_right = right;
    }

    /// Токи двух вентильных ветвей по предыдущему интеграционному шагу.
    void setTractionLoadCurrents(double left,
                                 double right)
    {
        I_traction_left = left;
        I_traction_right = right;
    }

    /// Нормальная нагрузка обмотки собственных нужд.
    /// В этапе 6.9A она оценивается агрегированно по включённым машинам.
    void setOwnNeedsLoadCurrent(double value)
    {
        I_own_needs_normal = value;
    }

    /// Функциональный ток КЗ первичной обмотки из fault-model 6.8.
    /// Это минимальный ток, который должен увидеть РМТ до отключения ГВ.
    void setPrimaryFaultCurrentFloor(double value)
    {
        I_primary_fault_floor = value;
    }

    /// КЗ обмотки собственных нужд из fault-model 6.8.
    void setOwnNeedsShortFault(bool active,
                               double fault_current)
    {
        own_needs_short_active = active;
        I_own_needs_fault = fault_current;
    }

    // ------------------------------------------------------------------
    // Этап 6.9B: теплогидравлическая часть.
    // ------------------------------------------------------------------
    void setAmbientTemperatureC(double value)
    {
        ambient_temperature_c = value;
    }

    void setOilPumpHydraulicState(bool powered,
                                  bool ready,
                                  double flow_m3h)
    {
        oil_pump_powered = powered;
        oil_pump_ready = ready;
        oil_flow_command_m3h = flow_m3h;
    }

    /// Stage 6.9D: heat transferred from the oil-cooled 4TT motor into oil.
    void setOilPumpMotorHeatW(double value)
    {
        oil_pump_motor_heat_w = (value > 0.0) ? value : 0.0;
    }

    double getOilPumpMotorHeatW() const { return oil_pump_motor_heat_w; }

    void setRadiatorAirState(bool traction_air_path,
                             bool mv3_ready,
                             bool mv4_ready)
    {
        radiator_traction_air_path = traction_air_path;
        mv3_cooling_ready = mv3_ready;
        mv4_cooling_ready = mv4_ready;
    }

    /// Отдельный тепловой шаг вызывается после auxiliary-machines,
    /// когда уже известны фактические состояния 4ТТ-63/10 и МВ3/МВ4.
    void stepThermal(double t, double dt);

    double getAmbientTemperatureC() const { return ambient_temperature_c; }
    double getPrimaryWindingTemperatureC() const { return T_primary_winding_c; }
    double getTractionWindingTemperatureC(size_t idx) const
    {
        return (idx == 0) ? T_traction_left_winding_c : T_traction_right_winding_c;
    }
    double getOwnNeedsWindingTemperatureC() const { return T_own_needs_winding_c; }
    double getCoreTemperatureC() const { return T_core_c; }
    double getOilBulkTemperatureC() const { return T_oil_bulk_c; }
    double getOilTopTemperatureC() const { return T_oil_top_c; }
    double getRadiatorTemperatureC() const { return T_radiator_c; }
    double getHottestWindingTemperatureC() const;

    double getOilFlowM3h() const { return oil_flow_effective_m3h; }
    double getOilMassFlowKgS() const { return oil_mass_flow_kg_s; }
    double getOilCirculationFactor() const { return oil_circulation_factor; }
    bool isOilPumpPoweredThermal() const { return oil_pump_powered; }
    bool isOilPumpReadyThermal() const { return oil_pump_ready; }

    double getRadiatorAirFlowM3Min() const { return radiator_airflow_m3_min; }
    double getRadiatorAirFactor() const { return radiator_air_factor; }
    bool isRadiatorTractionAirPath() const { return radiator_traction_air_path; }
    bool isMV3CoolingReady() const { return mv3_cooling_ready; }
    bool isMV4CoolingReady() const { return mv4_cooling_ready; }
    double getRadiatorUA_WPerK() const { return radiator_ua_w_per_k; }

    double getWindingToOilHeatW() const { return Q_windings_to_oil_w; }
    double getCoreToOilHeatW() const { return Q_core_to_oil_w; }
    double getRadiatorAirHeatW() const { return Q_radiator_air_w; }
    double getTankAmbientHeatW() const { return Q_tank_ambient_w; }

    double getPrimaryResistanceMultiplier() const;
    double getTractionResistanceMultiplier(size_t idx) const;
    double getOwnNeedsResistanceMultiplier() const;

    bool isOilOver85C() const { return T_oil_top_c >= oil_continuous_limit_c; }
    bool isOilOver95C() const { return T_oil_top_c >= oil_shorttime_limit_c; }

    // ------------------------------------------------------------------
    // Совместимый API прежних этапов.
    // ------------------------------------------------------------------
    double getTractionVoltage1() const { return branch_left.U_load; }
    double getTractionVoltage2() const { return branch_right.U_load; }
    double getOwnNeedsVoltage() const { return own_needs.U_load; }
    double getSectionVoltage() const;

    // ------------------------------------------------------------------
    // Первичная сторона.
    // ------------------------------------------------------------------
    double getPrimaryVoltage() const { return U_primary_abs; }
    double getPrimaryCurrent() const { return I_primary; }
    double getRatedPrimaryCurrent() const { return rated_primary_current; }
    double getPrimaryLoadRatio() const;
    double getNoLoadCurrent() const { return I_no_load; }

    // ------------------------------------------------------------------
    // Потери и энергетика.
    // ------------------------------------------------------------------
    double getCoreLoss() const { return P_core_loss; }
    double getCopperLoss() const { return P_copper_loss; }
    double getStrayLoss() const { return P_stray_loss; }
    double getTotalLoss() const { return P_total_loss; }
    double getEfficiency() const { return efficiency; }
    double getInputApparentPower() const { return S_input; }
    double getOutputActivePower() const { return P_output; }

    // ------------------------------------------------------------------
    // Тяговые ветви.
    // ------------------------------------------------------------------
    double getTractionOpenCircuitVoltage(size_t idx) const;
    double getTractionLoadedVoltage(size_t idx) const;
    double getTractionCurrent(size_t idx) const;
    double getTractionEquivalentResistance(size_t idx) const;
    double getTractionEquivalentReactance(size_t idx) const;
    double getTractionEquivalentImpedance(size_t idx) const;
    double getTractionVoltageDrop(size_t idx) const;
    double getTractionCopperLoss(size_t idx) const;
    double getTractionLoadRatio(size_t idx) const;
    double getTractionEffectiveUkPercent(size_t idx) const;

    // ------------------------------------------------------------------
    // Собственные нужды.
    // ------------------------------------------------------------------
    double getOwnNeedsOpenCircuitVoltage() const { return own_needs.U_oc; }
    double getOwnNeedsCurrent() const { return own_needs.I; }
    double getOwnNeedsNormalCurrent() const { return I_own_needs_normal_effective; }
    double getOwnNeedsFaultCurrent() const { return I_own_needs_fault_effective; }
    double getOwnNeedsEquivalentResistance() const { return own_needs.R_eq; }
    double getOwnNeedsEquivalentReactance() const { return own_needs.X_eq; }
    double getOwnNeedsCopperLoss() const { return P_own_needs_copper; }
    double getOwnNeedsLoadRatio() const;
    bool isOwnNeedsShortActive() const { return own_needs_short_active; }

    bool isElectricallyPowered() const { return electrically_powered; }

    sound_state_t getSoundState(size_t idx = 0) const override;
    float getSoundSignal(size_t idx = 0) const override;

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    struct BranchState
    {
        double U_nominal = 0.0;
        double U_oc = 0.0;
        double U_load = 0.0;
        double I = 0.0;
        double R_eq = 0.0;
        double X_eq = 0.0;
        double Z_eq = 0.0;
        double voltage_drop = 0.0;
        double effective_uk_percent = 0.0;
        double P_output = 0.0;
        double Q_output = 0.0;
        double Q_leakage = 0.0;
    };

    double U_primary = 0.0;
    double U_primary_abs = 0.0;

    double U_nominal_left = 0.0;
    double U_nominal_right = 0.0;

    double I_traction_left = 0.0;
    double I_traction_right = 0.0;
    double I_own_needs_normal = 0.0;
    double I_primary_fault_floor = 0.0;

    bool own_needs_short_active = false;
    double I_own_needs_fault = 0.0;

    BranchState branch_left;
    BranchState branch_right;
    BranchState own_needs;

    double I_own_needs_normal_effective = 0.0;
    double I_own_needs_fault_effective = 0.0;

    double I_primary = 0.0;
    double I_no_load = 0.0;

    double P_core_loss = 0.0;
    double P_primary_copper = 0.0;
    double P_traction_left_copper = 0.0;
    double P_traction_right_copper = 0.0;
    double P_own_needs_copper = 0.0;
    double P_copper_loss = 0.0;
    double P_stray_loss = 0.0;
    double P_total_loss = 0.0;
    double P_output = 0.0;
    double S_input = 0.0;
    double efficiency = 0.0;

    bool electrically_powered = false;

    // ------------------------------------------------------------------
    // SOURCE: паспортные/ремонтные данные ОДЦЭ-5000/25Б.
    // ------------------------------------------------------------------
    double nominal_primary = 25000.0;
    double rated_primary_power_kva = 4485.0;
    double rated_primary_current = 179.4;

    double traction_full_voltage = 1218.0;
    double traction_base_voltage = 638.0;
    double regulation_section_nominal = 145.0;
    double rated_traction_current = 1750.0;
    double hourly_traction_current = 1840.0;

    double own_needs_nominal = 406.0;
    double rated_own_needs_current = 550.0;
    double reserve_own_needs_current = 1000.0;

    double primary_resistance = 0.73000;
    double traction_base_resistance = 0.00175;
    std::array<double, 5> regulation_resistance =
    {
        0.0,
        0.00075,
        0.00140,
        0.00205,
        0.00260
    };
    double own_needs_resistance = 0.00340;

    // Источниковые контрольные точки uк для тяговых выводов.
    double uk_203 = 49.3;
    double uk_348 = 22.4;
    double uk_493 = 12.6;
    double uk_638 = 8.3;
    double uk_783 = 6.9;
    double uk_928 = 7.2;
    double uk_1073 = 7.8;
    double uk_1218 = 8.7;
    double own_needs_uk_percent = 2.7;

    double core_loss_nominal = 7000.0;
    double core_loss_29kv = 11000.0;
    double no_load_current_percent_25kv = 2.6;
    double no_load_current_percent_29kv = 4.0;
    double total_loss_nominal = 83000.0;

    // ------------------------------------------------------------------
    // MODEL/CALIBRATION: не паспортные константы.
    // ------------------------------------------------------------------
    double traction_power_factor = 0.90;
    double own_needs_power_factor = 0.79;
    double min_live_primary_voltage = 1000.0;

    double core_loss_voltage_exponent = 3.0453113338;
    double no_load_current_voltage_exponent = 2.9024585719;
    double nominal_stray_loss = 0.0;

    // ------------------------------------------------------------------
    // 6.9B SOURCE / PHYSICAL CONSTANTS.
    // ------------------------------------------------------------------
    double oil_mass_kg = 1300.0;
    double active_part_mass_kg = 5100.0;
    double total_transformer_mass_kg = 8000.0;
    double nominal_oil_flow_m3h = 63.0;
    double nominal_radiator_airflow_m3_min = 330.0;

    // Copper resistance values above are source measurements at 15 C.
    double winding_resistance_reference_c = 15.0;
    double copper_alpha_per_k = 0.00393;

    // ------------------------------------------------------------------
    // 6.9B MODEL / CALIBRATION.
    // Oil properties and lumped capacities/UA are explicit tunables.
    // ------------------------------------------------------------------
    double ambient_temperature_c = 20.0;
    double oil_density_kg_m3 = 850.0;
    double oil_cp_j_kg_k = 1900.0;

    double C_primary_winding_j_k = 420000.0;
    double C_traction_left_winding_j_k = 360000.0;
    double C_traction_right_winding_j_k = 360000.0;
    double C_own_needs_winding_j_k = 120000.0;
    double C_core_j_k = 1450000.0;

    double oil_bulk_fraction = 0.65;
    double oil_top_fraction = 0.20;
    double oil_radiator_fraction = 0.15;

    double G_primary_to_oil_w_k = 950.0;
    double G_traction_to_oil_w_k = 800.0;
    double G_own_needs_to_oil_w_k = 240.0;
    double G_core_to_oil_w_k = 520.0;
    double G_bulk_top_natural_w_k = 450.0;

    double tank_natural_ua_w_k = 120.0;
    double radiator_natural_ua_w_k = 70.0;
    double radiator_forced_ua_w_k = 1750.0;
    double stray_to_windings_fraction = 0.50;

    double oil_continuous_limit_c = 85.0;
    double oil_shorttime_limit_c = 95.0;
    double thermal_max_substep_s = 0.50;

    // Thermal state.
    double T_primary_winding_c = 20.0;
    double T_traction_left_winding_c = 20.0;
    double T_traction_right_winding_c = 20.0;
    double T_own_needs_winding_c = 20.0;
    double T_core_c = 20.0;
    double T_oil_bulk_c = 20.0;
    double T_oil_top_c = 20.0;
    double T_radiator_c = 20.0;

    bool oil_pump_powered = false;
    bool oil_pump_ready = false;
    double oil_flow_command_m3h = 0.0;
    double oil_pump_motor_heat_w = 0.0;
    double oil_flow_effective_m3h = 0.0;
    double oil_mass_flow_kg_s = 0.0;
    double oil_circulation_factor = 0.0;

    bool radiator_traction_air_path = true;
    bool mv3_cooling_ready = false;
    bool mv4_cooling_ready = false;
    double radiator_airflow_m3_min = 0.0;
    double radiator_air_factor = 0.0;
    double radiator_ua_w_per_k = 0.0;

    double Q_windings_to_oil_w = 0.0;
    double Q_core_to_oil_w = 0.0;
    double Q_radiator_air_w = 0.0;
    double Q_tank_ambient_w = 0.0;

    sound_state_t sound = sound_state_t(true, 0.0f);

    double clampNonNegative(double value) const;
    double resistanceMultiplierForTemperature(double temperature_c) const;
    double temperatureCorrectedResistance(double r_ref, double temperature_c) const;
    double regulationResistanceForVoltage(double nominal_voltage) const;
    double tractionImpedanceForVoltage(double nominal_voltage) const;
    double tractionUkPercentForVoltage(double nominal_voltage,
                                       double z_eq) const;

    void calculateTractionBranch(BranchState &branch,
                                 double nominal_voltage,
                                 double load_current,
                                 double voltage_scale,
                                 double winding_temperature_c);

    void calculateOwnNeedsBranch(double voltage_scale);
    void calculateLossesAndPrimaryCurrent(double voltage_scale);
    void resetElectricalState();
    void thermalSubstep(double dt);
};

#endif // VL80_TRAC_TRANSFORMER_H
