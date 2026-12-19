#include "vl80-trac-transformer.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace
{
constexpr double EPS = 1.0e-9;

struct ZAnchor
{
    double voltage;
    double uk_percent;
};

double safeSinFromCos(double cos_phi)
{
    const double c = std::clamp(cos_phi, 0.0, 1.0);
    return std::sqrt(std::max(0.0, 1.0 - c * c));
}

double linearInterpolate(double x,
                         double x0,
                         double y0,
                         double x1,
                         double y1)
{
    if (std::abs(x1 - x0) < EPS)
        return y0;

    const double k = std::clamp((x - x0) / (x1 - x0), 0.0, 1.0);
    return y0 + (y1 - y0) * k;
}
}

VL80TracTransformer::VL80TracTransformer(QObject *parent)
    : Device(parent)
{
}

double VL80TracTransformer::clampNonNegative(double value) const
{
    return std::max(0.0, value);
}

double VL80TracTransformer::getSectionVoltage() const
{
    if (nominal_primary <= EPS)
        return 0.0;

    return U_primary_abs *
           regulation_section_nominal /
           nominal_primary;
}

double VL80TracTransformer::getPrimaryLoadRatio() const
{
    if (rated_primary_current <= EPS)
        return 0.0;

    return I_primary / rated_primary_current;
}

double VL80TracTransformer::getOwnNeedsLoadRatio() const
{
    if (rated_own_needs_current <= EPS)
        return 0.0;

    return own_needs.I / rated_own_needs_current;
}

double VL80TracTransformer::getTractionOpenCircuitVoltage(size_t idx) const
{
    return (idx == 0) ? branch_left.U_oc : branch_right.U_oc;
}

double VL80TracTransformer::getTractionLoadedVoltage(size_t idx) const
{
    return (idx == 0) ? branch_left.U_load : branch_right.U_load;
}

double VL80TracTransformer::getTractionCurrent(size_t idx) const
{
    return (idx == 0) ? branch_left.I : branch_right.I;
}

double VL80TracTransformer::getTractionEquivalentResistance(size_t idx) const
{
    return (idx == 0) ? branch_left.R_eq : branch_right.R_eq;
}

double VL80TracTransformer::getTractionEquivalentReactance(size_t idx) const
{
    return (idx == 0) ? branch_left.X_eq : branch_right.X_eq;
}

double VL80TracTransformer::getTractionEquivalentImpedance(size_t idx) const
{
    return (idx == 0) ? branch_left.Z_eq : branch_right.Z_eq;
}

double VL80TracTransformer::getTractionVoltageDrop(size_t idx) const
{
    return (idx == 0) ? branch_left.voltage_drop : branch_right.voltage_drop;
}

double VL80TracTransformer::getTractionCopperLoss(size_t idx) const
{
    return (idx == 0) ? P_traction_left_copper : P_traction_right_copper;
}

double VL80TracTransformer::getTractionLoadRatio(size_t idx) const
{
    if (rated_traction_current <= EPS)
        return 0.0;

    return getTractionCurrent(idx) / rated_traction_current;
}

double VL80TracTransformer::getTractionEffectiveUkPercent(size_t idx) const
{
    return (idx == 0)
        ? branch_left.effective_uk_percent
        : branch_right.effective_uk_percent;
}

sound_state_t VL80TracTransformer::getSoundState(size_t idx) const
{
    (void)idx;
    return sound;
}

float VL80TracTransformer::getSoundSignal(size_t idx) const
{
    (void)idx;
    return sound.createSoundSignal();
}

double VL80TracTransformer::resistanceMultiplierForTemperature(
    double temperature_c) const
{
    // Copper temperature law around the 15 C source measurement reference.
    // Alpha is configurable; clamp only protects the numerical model from
    // pathological configuration values.
    return std::clamp(
        1.0 + copper_alpha_per_k *
              (temperature_c - winding_resistance_reference_c),
        0.50,
        2.50);
}

double VL80TracTransformer::temperatureCorrectedResistance(
    double r_ref,
    double temperature_c) const
{
    return std::max(0.0, r_ref) *
           resistanceMultiplierForTemperature(temperature_c);
}

double VL80TracTransformer::getHottestWindingTemperatureC() const
{
    return std::max(
        std::max(T_primary_winding_c, T_own_needs_winding_c),
        std::max(T_traction_left_winding_c, T_traction_right_winding_c));
}

double VL80TracTransformer::getPrimaryResistanceMultiplier() const
{
    return resistanceMultiplierForTemperature(T_primary_winding_c);
}

double VL80TracTransformer::getTractionResistanceMultiplier(size_t idx) const
{
    return resistanceMultiplierForTemperature(
        (idx == 0)
        ? T_traction_left_winding_c
        : T_traction_right_winding_c);
}

double VL80TracTransformer::getOwnNeedsResistanceMultiplier() const
{
    return resistanceMultiplierForTemperature(T_own_needs_winding_c);
}

//------------------------------------------------------------------------------
// Сопротивление регулирующей части.
//
// SOURCE:
// 01-4 = 0.00075 Ohm
// 01-3 = 0.00140 Ohm
// 01-2 = 0.00205 Ohm
// 01-1 = 0.00260 Ohm
//
// MODEL:
// ЭКГ этапа 6.4 имеет также половинные электрические ступени 72.5 В.
// Для них сопротивление линейно интерполируется между измеренными точками.
//------------------------------------------------------------------------------
double VL80TracTransformer::regulationResistanceForVoltage(
    double nominal_voltage) const
{
    const double regulation_voltage =
        std::clamp(
            std::abs(nominal_voltage - traction_base_voltage),
            0.0,
            4.0 * regulation_section_nominal);

    if (regulation_section_nominal <= EPS)
        return 0.0;

    const double sections =
        regulation_voltage / regulation_section_nominal;

    const int lower =
        std::clamp(static_cast<int>(std::floor(sections)), 0, 4);

    const int upper =
        std::clamp(lower + 1, 0, 4);

    if (lower == upper)
        return regulation_resistance[static_cast<size_t>(lower)];

    return linearInterpolate(
        sections,
        static_cast<double>(lower),
        regulation_resistance[static_cast<size_t>(lower)],
        static_cast<double>(upper),
        regulation_resistance[static_cast<size_t>(upper)]);
}

//------------------------------------------------------------------------------
// Эквивалентный |Z| тяговой ветви из контрольных точек опыта КЗ.
//
// Источник задаёт uк для 203, 348, 493, 638, 783, 928, 1073 и 1218 В.
// Пересчитываем каждую точку в Ohm: Z = uk * U / Iн.
// Затем интерполируем Z между испытанными точками.
//
// Для 58 и 130.5 В исходный документ не даёт отдельного uк.
// В 6.9A не экстраполируем огромный процент uк: удерживаем абсолютное Z
// на уровне ближайшей подтверждённой точки 203 В. Это MODEL approximation.
//------------------------------------------------------------------------------
double VL80TracTransformer::tractionImpedanceForVoltage(
    double nominal_voltage) const
{
    const double u = std::abs(nominal_voltage);

    if (u <= EPS || rated_traction_current <= EPS)
        return 0.0;

    const std::array<ZAnchor, 8> anchors =
    {{
        {203.0, uk_203},
        {348.0, uk_348},
        {493.0, uk_493},
        {638.0, uk_638},
        {783.0, uk_783},
        {928.0, uk_928},
        {1073.0, uk_1073},
        {1218.0, uk_1218}
    }};

    const auto zAt = [this](const ZAnchor &a)
    {
        return (a.uk_percent / 100.0) *
               a.voltage /
               rated_traction_current;
    };

    if (u <= anchors.front().voltage)
        return zAt(anchors.front());

    if (u >= anchors.back().voltage)
        return zAt(anchors.back());

    for (size_t i = 1; i < anchors.size(); ++i)
    {
        if (u <= anchors[i].voltage)
        {
            return linearInterpolate(
                u,
                anchors[i - 1].voltage,
                zAt(anchors[i - 1]),
                anchors[i].voltage,
                zAt(anchors[i]));
        }
    }

    return zAt(anchors.back());
}

double VL80TracTransformer::tractionUkPercentForVoltage(
    double nominal_voltage,
    double z_eq) const
{
    const double u = std::abs(nominal_voltage);

    if (u <= EPS || rated_traction_current <= EPS)
        return 0.0;

    return 100.0 * z_eq * rated_traction_current / u;
}

void VL80TracTransformer::calculateTractionBranch(
    BranchState &branch,
    double nominal_voltage,
    double load_current,
    double voltage_scale,
    double winding_temperature_c)
{
    branch = BranchState();

    branch.U_nominal = clampNonNegative(nominal_voltage);
    branch.U_oc = branch.U_nominal * voltage_scale;
    branch.I = clampNonNegative(load_current);

    if (branch.U_nominal <= EPS || branch.U_oc <= EPS)
        return;

    const double R_secondary_ref =
        traction_base_resistance +
        regulationResistanceForVoltage(branch.U_nominal);

    // Пересчитываем сопротивление сетевой обмотки к данной вторичной ЭДС.
    const double ratio =
        branch.U_nominal /
        std::max(nominal_primary, EPS);

    const double R_primary_referred_ref =
        primary_resistance * ratio * ratio;

    // Leakage reactance is reconstructed from the source short-circuit
    // impedance at the reference resistance temperature. Temperature then
    // changes only the copper R component, not the leakage X component.
    const double R_ref_eq =
        R_secondary_ref + R_primary_referred_ref;

    const double Z_ref =
        std::max(
            R_ref_eq,
            tractionImpedanceForVoltage(branch.U_nominal));

    branch.X_eq =
        std::sqrt(
            std::max(
                0.0,
                Z_ref * Z_ref -
                R_ref_eq * R_ref_eq));

    const double R_secondary_temp =
        temperatureCorrectedResistance(
            R_secondary_ref,
            winding_temperature_c);

    const double R_primary_referred_temp =
        temperatureCorrectedResistance(
            R_primary_referred_ref,
            T_primary_winding_c);

    branch.R_eq =
        R_secondary_temp + R_primary_referred_temp;

    branch.Z_eq =
        std::sqrt(
            branch.R_eq * branch.R_eq +
            branch.X_eq * branch.X_eq);

    branch.effective_uk_percent =
        tractionUkPercentForVoltage(
            branch.U_nominal,
            branch.Z_eq);

    const double cos_phi =
        std::clamp(traction_power_factor, 0.0, 1.0);
    const double sin_phi = safeSinFromCos(cos_phi);

    // Approximate transformer voltage regulation formula.
    // R/X are source-grounded equivalent parameters; cos(phi) is a
    // calibration parameter because rectifier current is non-sinusoidal.
    const double drop_at_nominal_primary =
        branch.I *
        (branch.R_eq * cos_phi +
         branch.X_eq * sin_phi);

    branch.voltage_drop =
        drop_at_nominal_primary * voltage_scale;

    branch.U_load =
        std::max(0.0,
                 branch.U_oc - branch.voltage_drop);

    branch.P_output =
        branch.U_load * branch.I * cos_phi;

    branch.Q_output =
        branch.U_load * branch.I * sin_phi;

    branch.Q_leakage =
        branch.I * branch.I * branch.X_eq;
}

void VL80TracTransformer::calculateOwnNeedsBranch(
    double voltage_scale)
{
    own_needs = BranchState();

    own_needs.U_nominal = own_needs_nominal;
    own_needs.U_oc = own_needs_nominal * voltage_scale;

    I_own_needs_normal_effective =
        std::clamp(
            clampNonNegative(I_own_needs_normal),
            0.0,
            reserve_own_needs_current);

    I_own_needs_fault_effective =
        own_needs_short_active
        ? clampNonNegative(I_own_needs_fault)
        : 0.0;

    own_needs.I =
        own_needs_short_active
        ? std::max(I_own_needs_normal_effective,
                   I_own_needs_fault_effective)
        : I_own_needs_normal_effective;

    const double ratio =
        own_needs_nominal /
        std::max(nominal_primary, EPS);

    const double R_secondary_ref =
        own_needs_resistance;

    const double R_primary_referred_ref =
        primary_resistance * ratio * ratio;

    const double R_ref_eq =
        R_secondary_ref + R_primary_referred_ref;

    const double Z_ref =
        std::max(
            R_ref_eq,
            (own_needs_uk_percent / 100.0) *
            own_needs_nominal /
            std::max(rated_own_needs_current, EPS));

    own_needs.X_eq =
        std::sqrt(
            std::max(
                0.0,
                Z_ref * Z_ref -
                R_ref_eq * R_ref_eq));

    own_needs.R_eq =
        temperatureCorrectedResistance(
            R_secondary_ref,
            T_own_needs_winding_c) +
        temperatureCorrectedResistance(
            R_primary_referred_ref,
            T_primary_winding_c);

    own_needs.Z_eq =
        std::sqrt(
            own_needs.R_eq * own_needs.R_eq +
            own_needs.X_eq * own_needs.X_eq);

    own_needs.effective_uk_percent =
        own_needs_uk_percent;

    const double cos_phi =
        std::clamp(own_needs_power_factor, 0.0, 1.0);
    const double sin_phi = safeSinFromCos(cos_phi);

    if (own_needs_short_active)
    {
        // Functional short from stage 6.8:
        // relay 113 receives the specified fault current, while the terminal
        // voltage of the 406-V winding collapses until protection operates.
        own_needs.U_load = 0.0;
        own_needs.voltage_drop = own_needs.U_oc;
        own_needs.P_output = 0.0;
        own_needs.Q_output = 0.0;
    }
    else
    {
        const double drop_at_nominal_primary =
            own_needs.I *
            (own_needs.R_eq * cos_phi +
             own_needs.X_eq * sin_phi);

        own_needs.voltage_drop =
            drop_at_nominal_primary * voltage_scale;

        own_needs.U_load =
            std::max(
                0.0,
                own_needs.U_oc - own_needs.voltage_drop);

        own_needs.P_output =
            own_needs.U_load *
            own_needs.I *
            cos_phi;

        own_needs.Q_output =
            own_needs.U_load *
            own_needs.I *
            sin_phi;
    }

    own_needs.Q_leakage =
        own_needs.I * own_needs.I * own_needs.X_eq;
}

void VL80TracTransformer::calculateLossesAndPrimaryCurrent(
    double voltage_scale)
{
    const double U = U_primary_abs;

    if (U <= EPS)
        return;

    // --------------------------------------------------------------
    // Потери холостого хода и ток холостого хода.
    // Exponents are MODEL fits through source points 25/29 kV.
    // --------------------------------------------------------------
    const double v_ratio =
        U / std::max(nominal_primary, EPS);

    P_core_loss =
        core_loss_nominal *
        std::pow(v_ratio,
                 core_loss_voltage_exponent);

    const double I0_nominal =
        rated_primary_current *
        no_load_current_percent_25kv /
        100.0;

    I_no_load =
        I0_nominal *
        std::pow(v_ratio,
                 no_load_current_voltage_exponent);

    const double I_core_active =
        P_core_loss / U;

    const double I_magnetizing =
        std::sqrt(
            std::max(
                0.0,
                I_no_load * I_no_load -
                I_core_active * I_core_active));

    const double Q_magnetizing =
        U * I_magnetizing;

    // --------------------------------------------------------------
    // Медные потери вторичных обмоток.
    // Здесь используются именно DC winding resistances from source,
    // а не R_eq модели регулирования напряжения, чтобы не удваивать
    // сопротивление первичной обмотки.
    // --------------------------------------------------------------
    const double R_left_secondary =
        temperatureCorrectedResistance(
            traction_base_resistance +
            regulationResistanceForVoltage(branch_left.U_nominal),
            T_traction_left_winding_c);

    const double R_right_secondary =
        temperatureCorrectedResistance(
            traction_base_resistance +
            regulationResistanceForVoltage(branch_right.U_nominal),
            T_traction_right_winding_c);

    P_traction_left_copper =
        branch_left.I * branch_left.I *
        R_left_secondary;

    P_traction_right_copper =
        branch_right.I * branch_right.I *
        R_right_secondary;

    P_own_needs_copper =
        own_needs.I * own_needs.I *
        temperatureCorrectedResistance(
            own_needs_resistance,
            T_own_needs_winding_c);

    // --------------------------------------------------------------
    // Добавочные потери.
    // SOURCE gives total electrical loss 83 kW, but not a unique split.
    // Residual at nominal load is therefore a MODEL component and scales
    // approximately with load squared.
    // --------------------------------------------------------------
    const double S_secondary_reference =
        branch_left.U_oc * branch_left.I +
        branch_right.U_oc * branch_right.I +
        own_needs.U_oc * own_needs.I;

    const double rated_va =
        rated_primary_power_kva * 1000.0;

    const double load_ratio =
        (rated_va > EPS)
        ? S_secondary_reference / rated_va
        : 0.0;

    P_stray_loss =
        nominal_stray_loss *
        load_ratio * load_ratio;

    const double P_secondary_output =
        branch_left.P_output +
        branch_right.P_output +
        own_needs.P_output;

    const double Q_secondary_output =
        branch_left.Q_output +
        branch_right.Q_output +
        own_needs.Q_output;

    const double Q_leakage =
        branch_left.Q_leakage +
        branch_right.Q_leakage +
        own_needs.Q_leakage;

    const double P_secondary_copper =
        P_traction_left_copper +
        P_traction_right_copper +
        P_own_needs_copper;

    // The primary copper loss depends on primary current. A few algebraic
    // fixed-point iterations are sufficient for this static equivalent.
    double I_est =
        std::sqrt(
            std::pow(
                P_secondary_output +
                P_core_loss +
                P_secondary_copper +
                P_stray_loss,
                2.0) +
            std::pow(
                Q_secondary_output +
                Q_leakage +
                Q_magnetizing,
                2.0)) /
        U;

    for (int iter = 0; iter < 3; ++iter)
    {
        if (I_primary_fault_floor > 0.0)
            I_est = std::max(I_est, I_primary_fault_floor);

        const double P_primary_cu_iter =
            I_est * I_est *
            temperatureCorrectedResistance(
                primary_resistance,
                T_primary_winding_c);

        const double P_in_iter =
            P_secondary_output +
            P_core_loss +
            P_secondary_copper +
            P_primary_cu_iter +
            P_stray_loss;

        const double Q_in_iter =
            Q_secondary_output +
            Q_leakage +
            Q_magnetizing;

        I_est =
            std::sqrt(
                P_in_iter * P_in_iter +
                Q_in_iter * Q_in_iter) /
            U;
    }

    if (I_primary_fault_floor > 0.0)
        I_est = std::max(I_est, I_primary_fault_floor);

    I_primary = I_est;

    P_primary_copper =
        I_primary * I_primary *
        temperatureCorrectedResistance(
            primary_resistance,
            T_primary_winding_c);

    P_copper_loss =
        P_primary_copper +
        P_secondary_copper;

    P_total_loss =
        P_core_loss +
        P_copper_loss +
        P_stray_loss;

    P_output =
        P_secondary_output;

    S_input =
        U * I_primary;

    const double P_in =
        P_output + P_total_loss;

    efficiency =
        (P_in > EPS)
        ? std::clamp(P_output / P_in, 0.0, 1.0)
        : 0.0;

    (void)voltage_scale;
}

void VL80TracTransformer::resetElectricalState()
{
    U_primary_abs = 0.0;
    branch_left = BranchState();
    branch_right = BranchState();
    own_needs = BranchState();

    I_own_needs_normal_effective = 0.0;
    I_own_needs_fault_effective = 0.0;
    I_primary = 0.0;
    I_no_load = 0.0;

    P_core_loss = 0.0;
    P_primary_copper = 0.0;
    P_traction_left_copper = 0.0;
    P_traction_right_copper = 0.0;
    P_own_needs_copper = 0.0;
    P_copper_loss = 0.0;
    P_stray_loss = 0.0;
    P_total_loss = 0.0;
    P_output = 0.0;
    S_input = 0.0;
    efficiency = 0.0;
    electrically_powered = false;
}

void VL80TracTransformer::stepThermal(double t, double dt)
{
    (void)t;

    const double safe_dt = std::max(0.0, dt);
    if (safe_dt <= EPS)
        return;

    oil_flow_effective_m3h =
        std::clamp(
            oil_flow_command_m3h,
            0.0,
            std::max(1.0, nominal_oil_flow_m3h * 1.20));

    oil_mass_flow_kg_s =
        oil_flow_effective_m3h *
        oil_density_kg_m3 /
        3600.0;

    oil_circulation_factor =
        (nominal_oil_flow_m3h > EPS)
        ? std::clamp(
              oil_flow_effective_m3h / nominal_oil_flow_m3h,
              0.0,
              1.20)
        : 0.0;

    const double fan_fraction =
        radiator_traction_air_path
        ? 0.5 *
          ((mv3_cooling_ready ? 1.0 : 0.0) +
           (mv4_cooling_ready ? 1.0 : 0.0))
        : 0.0;

    radiator_air_factor =
        std::clamp(fan_fraction, 0.0, 1.0);

    radiator_airflow_m3_min =
        nominal_radiator_airflow_m3_min *
        radiator_air_factor;

    radiator_ua_w_per_k =
        radiator_natural_ua_w_k +
        radiator_forced_ua_w_k *
        radiator_air_factor;

    const double max_step =
        std::max(0.05, thermal_max_substep_s);

    const int substeps =
        std::max(
            1,
            static_cast<int>(std::ceil(safe_dt / max_step)));

    const double h = safe_dt / static_cast<double>(substeps);

    for (int i = 0; i < substeps; ++i)
        thermalSubstep(h);
}

void VL80TracTransformer::thermalSubstep(double dt)
{
    const double oil_capacity_total =
        std::max(1.0, oil_mass_kg * oil_cp_j_kg_k);

    const double frac_sum =
        std::max(
            EPS,
            oil_bulk_fraction +
            oil_top_fraction +
            oil_radiator_fraction);

    const double C_bulk =
        oil_capacity_total * oil_bulk_fraction / frac_sum;
    const double C_top =
        oil_capacity_total * oil_top_fraction / frac_sum;
    const double C_radiator =
        oil_capacity_total * oil_radiator_fraction / frac_sum;

    const double P_winding_total =
        P_primary_copper +
        P_traction_left_copper +
        P_traction_right_copper +
        P_own_needs_copper;

    const double stray_winding =
        P_stray_loss *
        std::clamp(stray_to_windings_fraction, 0.0, 1.0);

    const double stray_core =
        P_stray_loss - stray_winding;

    double w_primary = 0.25;
    double w_left = 0.25;
    double w_right = 0.25;
    double w_aux = 0.25;

    if (P_winding_total > EPS)
    {
        w_primary = P_primary_copper / P_winding_total;
        w_left = P_traction_left_copper / P_winding_total;
        w_right = P_traction_right_copper / P_winding_total;
        w_aux = P_own_needs_copper / P_winding_total;
    }

    const double P_primary_heat =
        P_primary_copper + stray_winding * w_primary;
    const double P_left_heat =
        P_traction_left_copper + stray_winding * w_left;
    const double P_right_heat =
        P_traction_right_copper + stray_winding * w_right;
    const double P_aux_heat =
        P_own_needs_copper + stray_winding * w_aux;
    const double P_core_heat =
        P_core_loss + stray_core;

    const double Q_primary_oil =
        G_primary_to_oil_w_k *
        (T_primary_winding_c - T_oil_top_c);
    const double Q_left_oil =
        G_traction_to_oil_w_k *
        (T_traction_left_winding_c - T_oil_top_c);
    const double Q_right_oil =
        G_traction_to_oil_w_k *
        (T_traction_right_winding_c - T_oil_top_c);
    const double Q_aux_oil =
        G_own_needs_to_oil_w_k *
        (T_own_needs_winding_c - T_oil_top_c);
    const double Q_core_oil =
        G_core_to_oil_w_k *
        (T_core_c - T_oil_top_c);

    // Natural stratification equalises top and lower/bulk oil when the pump
    // is stopped. Positive value means heat flows from top to bulk.
    const double Q_top_bulk_natural =
        G_bulk_top_natural_w_k *
        (T_oil_top_c - T_oil_bulk_c);

    const double oil_heat_capacity_rate =
        oil_mass_flow_kg_s * oil_cp_j_kg_k;

    // Directed hydraulic loop: bulk/bottom -> winding channels/top ->
    // radiator -> bulk/bottom. These three advective terms sum to zero.
    const double Q_flow_top =
        oil_heat_capacity_rate *
        (T_oil_bulk_c - T_oil_top_c);

    const double Q_flow_radiator =
        oil_heat_capacity_rate *
        (T_oil_top_c - T_radiator_c);

    const double Q_flow_bulk =
        oil_heat_capacity_rate *
        (T_radiator_c - T_oil_bulk_c);

    const double Q_rad_air =
        radiator_ua_w_per_k *
        (T_radiator_c - ambient_temperature_c);

    const double Q_tank_bulk =
        0.70 * tank_natural_ua_w_k *
        (T_oil_bulk_c - ambient_temperature_c);

    const double Q_tank_top =
        0.30 * tank_natural_ua_w_k *
        (T_oil_top_c - ambient_temperature_c);

    T_primary_winding_c +=
        (P_primary_heat - Q_primary_oil) * dt /
        std::max(1.0, C_primary_winding_j_k);

    T_traction_left_winding_c +=
        (P_left_heat - Q_left_oil) * dt /
        std::max(1.0, C_traction_left_winding_j_k);

    T_traction_right_winding_c +=
        (P_right_heat - Q_right_oil) * dt /
        std::max(1.0, C_traction_right_winding_j_k);

    T_own_needs_winding_c +=
        (P_aux_heat - Q_aux_oil) * dt /
        std::max(1.0, C_own_needs_winding_j_k);

    T_core_c +=
        (P_core_heat - Q_core_oil) * dt /
        std::max(1.0, C_core_j_k);

    // Stage 6.9D: heat leaving the oil-cooled 4TT motor winding
    // enters the ODCE bulk-oil energy balance.
    T_oil_bulk_c +=
        (Q_flow_bulk + oil_pump_motor_heat_w +
         Q_top_bulk_natural - Q_tank_bulk) *
        dt / std::max(1.0, C_bulk);

    T_oil_top_c +=
        (Q_primary_oil + Q_left_oil + Q_right_oil + Q_aux_oil +
         Q_core_oil + Q_flow_top - Q_top_bulk_natural - Q_tank_top) *
        dt / std::max(1.0, C_top);

    T_radiator_c +=
        (Q_flow_radiator - Q_rad_air) *
        dt / std::max(1.0, C_radiator);

    // Numerical guardrails only; not protection thresholds.
    const double min_temp = ambient_temperature_c - 80.0;
    const double max_temp = 250.0;

    T_primary_winding_c = std::clamp(T_primary_winding_c, min_temp, max_temp);
    T_traction_left_winding_c = std::clamp(T_traction_left_winding_c, min_temp, max_temp);
    T_traction_right_winding_c = std::clamp(T_traction_right_winding_c, min_temp, max_temp);
    T_own_needs_winding_c = std::clamp(T_own_needs_winding_c, min_temp, max_temp);
    T_core_c = std::clamp(T_core_c, min_temp, max_temp);
    T_oil_bulk_c = std::clamp(T_oil_bulk_c, min_temp, max_temp);
    T_oil_top_c = std::clamp(T_oil_top_c, min_temp, max_temp);
    T_radiator_c = std::clamp(T_radiator_c, min_temp, max_temp);

    Q_windings_to_oil_w =
        Q_primary_oil + Q_left_oil + Q_right_oil + Q_aux_oil;
    Q_core_to_oil_w = Q_core_oil;
    Q_radiator_air_w = Q_rad_air;
    Q_tank_ambient_w = Q_tank_bulk + Q_tank_top;
}

void VL80TracTransformer::preStep(state_vector_t &Y,
                                  double t)
{
    (void)Y;
    (void)t;

    resetElectricalState();

    U_primary_abs = std::abs(U_primary);

    if (U_primary_abs < min_live_primary_voltage ||
        nominal_primary <= EPS)
    {
        sound.volume = 0.0f;
        return;
    }

    electrically_powered = true;

    const double voltage_scale =
        U_primary_abs / nominal_primary;

    calculateTractionBranch(
        branch_left,
        U_nominal_left,
        I_traction_left,
        voltage_scale,
        T_traction_left_winding_c);

    calculateTractionBranch(
        branch_right,
        U_nominal_right,
        I_traction_right,
        voltage_scale,
        T_traction_right_winding_c);

    calculateOwnNeedsBranch(
        voltage_scale);

    calculateLossesAndPrimaryCurrent(
        voltage_scale);

    const double sound_level =
        std::clamp(
            0.55 * voltage_scale +
            0.45 * getPrimaryLoadRatio(),
            0.0,
            1.25);

    sound.volume =
        static_cast<float>(sound_level);
}

void VL80TracTransformer::ode_system(const state_vector_t &Y,
                                     state_vector_t &dYdt,
                                     double t)
{
    (void)Y;
    (void)dYdt;
    (void)t;
}

void VL80TracTransformer::load_config(CfgReader &cfg)
{
    const QString sec = "Device";

    cfg.getDouble(sec, "NominalPrimaryVoltage", nominal_primary);
    cfg.getDouble(sec, "RatedPrimaryPowerKVA", rated_primary_power_kva);
    cfg.getDouble(sec, "RatedPrimaryCurrent", rated_primary_current);

    cfg.getDouble(sec, "TractionFullVoltage", traction_full_voltage);
    cfg.getDouble(sec, "TractionBaseVoltage", traction_base_voltage);
    cfg.getDouble(sec, "RegulationSectionVoltage", regulation_section_nominal);
    cfg.getDouble(sec, "RatedTractionCurrent", rated_traction_current);
    cfg.getDouble(sec, "HourlyTractionCurrent", hourly_traction_current);

    cfg.getDouble(sec, "OwnNeedsVoltage", own_needs_nominal);
    cfg.getDouble(sec, "RatedOwnNeedsCurrent", rated_own_needs_current);
    cfg.getDouble(sec, "ReserveOwnNeedsCurrent", reserve_own_needs_current);

    cfg.getDouble(sec, "PrimaryResistanceOhm", primary_resistance);
    cfg.getDouble(sec, "TractionBaseResistanceOhm", traction_base_resistance);
    cfg.getDouble(sec, "RegulationResistance1Ohm", regulation_resistance[1]);
    cfg.getDouble(sec, "RegulationResistance2Ohm", regulation_resistance[2]);
    cfg.getDouble(sec, "RegulationResistance3Ohm", regulation_resistance[3]);
    cfg.getDouble(sec, "RegulationResistance4Ohm", regulation_resistance[4]);
    cfg.getDouble(sec, "OwnNeedsResistanceOhm", own_needs_resistance);

    cfg.getDouble(sec, "TractionUk203Percent", uk_203);
    cfg.getDouble(sec, "TractionUk348Percent", uk_348);
    cfg.getDouble(sec, "TractionUk493Percent", uk_493);
    cfg.getDouble(sec, "TractionUk638Percent", uk_638);
    cfg.getDouble(sec, "TractionUk783Percent", uk_783);
    cfg.getDouble(sec, "TractionUk928Percent", uk_928);
    cfg.getDouble(sec, "TractionUk1073Percent", uk_1073);
    cfg.getDouble(sec, "TractionUk1218Percent", uk_1218);
    cfg.getDouble(sec, "OwnNeedsUkPercent", own_needs_uk_percent);

    cfg.getDouble(sec, "CoreLossNominalW", core_loss_nominal);
    cfg.getDouble(sec, "CoreLoss29kVW", core_loss_29kv);
    cfg.getDouble(sec, "NoLoadCurrentPercent25kV", no_load_current_percent_25kv);
    cfg.getDouble(sec, "NoLoadCurrentPercent29kV", no_load_current_percent_29kv);
    cfg.getDouble(sec, "TotalLossNominalW", total_loss_nominal);

    cfg.getDouble(sec, "TractionPowerFactor", traction_power_factor);
    cfg.getDouble(sec, "OwnNeedsPowerFactor", own_needs_power_factor);
    cfg.getDouble(sec, "MinLivePrimaryVoltage", min_live_primary_voltage);

    // 6.9B SOURCE / thermal-hydraulic.
    cfg.getDouble(sec, "OilMassKg", oil_mass_kg);
    cfg.getDouble(sec, "ActivePartMassKg", active_part_mass_kg);
    cfg.getDouble(sec, "TotalTransformerMassKg", total_transformer_mass_kg);
    cfg.getDouble(sec, "NominalOilFlowM3h", nominal_oil_flow_m3h);
    cfg.getDouble(sec, "NominalRadiatorAirflowM3Min", nominal_radiator_airflow_m3_min);
    cfg.getDouble(sec, "WindingResistanceReferenceC", winding_resistance_reference_c);
    cfg.getDouble(sec, "CopperAlphaPerK", copper_alpha_per_k);

    // 6.9B MODEL / CALIBRATION.
    double initial_temperature_c = T_oil_bulk_c;
    cfg.getDouble(sec, "InitialTransformerTemperatureC", initial_temperature_c);
    cfg.getDouble(sec, "AmbientTemperatureC", ambient_temperature_c);
    cfg.getDouble(sec, "OilDensityKgM3", oil_density_kg_m3);
    cfg.getDouble(sec, "OilCpJkgK", oil_cp_j_kg_k);

    cfg.getDouble(sec, "PrimaryWindingHeatCapacityJPerK", C_primary_winding_j_k);
    cfg.getDouble(sec, "TractionLeftHeatCapacityJPerK", C_traction_left_winding_j_k);
    cfg.getDouble(sec, "TractionRightHeatCapacityJPerK", C_traction_right_winding_j_k);
    cfg.getDouble(sec, "OwnNeedsHeatCapacityJPerK", C_own_needs_winding_j_k);
    cfg.getDouble(sec, "CoreHeatCapacityJPerK", C_core_j_k);

    cfg.getDouble(sec, "OilBulkFraction", oil_bulk_fraction);
    cfg.getDouble(sec, "OilTopFraction", oil_top_fraction);
    cfg.getDouble(sec, "OilRadiatorFraction", oil_radiator_fraction);

    cfg.getDouble(sec, "PrimaryToOilConductanceWPerK", G_primary_to_oil_w_k);
    cfg.getDouble(sec, "TractionToOilConductanceWPerK", G_traction_to_oil_w_k);
    cfg.getDouble(sec, "OwnNeedsToOilConductanceWPerK", G_own_needs_to_oil_w_k);
    cfg.getDouble(sec, "CoreToOilConductanceWPerK", G_core_to_oil_w_k);
    cfg.getDouble(sec, "BulkTopNaturalConductanceWPerK", G_bulk_top_natural_w_k);
    cfg.getDouble(sec, "TankNaturalUAWPerK", tank_natural_ua_w_k);
    cfg.getDouble(sec, "RadiatorNaturalUAWPerK", radiator_natural_ua_w_k);
    cfg.getDouble(sec, "RadiatorForcedUAWPerK", radiator_forced_ua_w_k);
    cfg.getDouble(sec, "StrayToWindingsFraction", stray_to_windings_fraction);

    cfg.getDouble(sec, "OilContinuousLimitC", oil_continuous_limit_c);
    cfg.getDouble(sec, "OilShorttimeLimitC", oil_shorttime_limit_c);
    cfg.getDouble(sec, "ThermalMaxSubstepS", thermal_max_substep_s);

    T_primary_winding_c = initial_temperature_c;
    T_traction_left_winding_c = initial_temperature_c;
    T_traction_right_winding_c = initial_temperature_c;
    T_own_needs_winding_c = initial_temperature_c;
    T_core_c = initial_temperature_c;
    T_oil_bulk_c = initial_temperature_c;
    T_oil_top_c = initial_temperature_c;
    T_radiator_c = initial_temperature_c;

    // Re-fit voltage exponents if the source points are valid.
    if (core_loss_nominal > EPS &&
        core_loss_29kv > EPS &&
        nominal_primary > EPS)
    {
        const double ratio_u = 29000.0 / nominal_primary;
        if (std::abs(ratio_u - 1.0) > EPS)
        {
            core_loss_voltage_exponent =
                std::log(core_loss_29kv / core_loss_nominal) /
                std::log(ratio_u);
        }
    }

    if (no_load_current_percent_25kv > EPS &&
        no_load_current_percent_29kv > EPS &&
        nominal_primary > EPS)
    {
        const double ratio_u = 29000.0 / nominal_primary;
        if (std::abs(ratio_u - 1.0) > EPS)
        {
            no_load_current_voltage_exponent =
                std::log(no_load_current_percent_29kv /
                         no_load_current_percent_25kv) /
                std::log(ratio_u);
        }
    }

    // Nominal copper-loss estimate from measured winding resistances.
    // Primary + two full traction branches + own-needs winding.
    const double nominal_copper =
        rated_primary_current * rated_primary_current * primary_resistance +
        2.0 * rated_traction_current * rated_traction_current *
            (traction_base_resistance + regulation_resistance[4]) +
        rated_own_needs_current * rated_own_needs_current *
            own_needs_resistance;

    nominal_stray_loss =
        std::max(
            0.0,
            total_loss_nominal -
            core_loss_nominal -
            nominal_copper);
}
