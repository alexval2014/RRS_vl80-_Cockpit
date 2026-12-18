#include "vl80s.h"

#include "dc-motor.h"
#include <vl80-out-signals.h>

#include <algorithm>
#include <cmath>

void VL80s::stepNB418K6Output()
{
    double max_commutation_risk = 0.0;
    bool commutation_warning_any = false;
    bool overspeed_any = false;
    bool field_transition_any = false;
    double total_magnetic_loss_w = 0.0;
    double total_motor_loss_w = 0.0;
    double beta_sum = 0.0;

    for (size_t i = 0; i < traction_motor.size(); ++i)
    {
        DCMotor *m = traction_motor[i];
        const int base = OUT_VL80_NB418_TED1_IA_A + static_cast<int>(i) * 10;

        analogSignal[base + 0] = static_cast<float>(m->getAncorCurrent());
        analogSignal[base + 1] = static_cast<float>(m->getFieldCurrent());
        analogSignal[base + 2] = static_cast<float>(m->getFieldShuntCurrent());
        analogSignal[base + 3] = static_cast<float>(m->getFieldCoefficientActual());
        analogSignal[base + 4] = static_cast<float>(m->getMagneticFluxWb());
        analogSignal[base + 5] = static_cast<float>(m->getBackEMFV());
        analogSignal[base + 6] = static_cast<float>(m->getTorque());
        analogSignal[base + 7] = static_cast<float>(m->getMagneticLossPower());
        analogSignal[base + 8] = static_cast<float>(m->getInternalLossPower());
        analogSignal[base + 9] = static_cast<float>(m->getCommutationRisk());

        max_commutation_risk = std::max(max_commutation_risk, m->getCommutationRisk());
        commutation_warning_any = commutation_warning_any || m->isCommutationWarning();
        overspeed_any = overspeed_any || m->isOverspeed();
        field_transition_any = field_transition_any || m->isFieldTransitionActive();
        total_magnetic_loss_w += m->getMagneticLossPower();
        total_motor_loss_w += m->getInternalLossPower();
        beta_sum += m->getFieldCoefficientActual();
    }

    const DCMotor *m0 = traction_motor.empty() ? nullptr : traction_motor[0];

    analogSignal[OUT_VL80_NB418_FIELD_STAGE] =
        m0 ? static_cast<float>(m0->getFieldWeakStage()) : 0.0f;
    analogSignal[OUT_VL80_NB418_FIELD_BETA_COMMAND] =
        m0 ? static_cast<float>(m0->getFieldCoefficientCommand()) : 0.0f;
    analogSignal[OUT_VL80_NB418_FIELD_RSH_OHM] =
        m0 ? static_cast<float>(m0->getEquivalentFieldShuntResistanceOhm()) : 0.0f;
    analogSignal[OUT_VL80_NB418_ISH_L_H] =
        m0 ? static_cast<float>(m0->getInductiveShuntInductanceH()) : 0.0f;
    analogSignal[OUT_VL80_NB418_FIELD_TRANSITION_ANY] =
        field_transition_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_COMMUTATION_RISK_MAX] =
        static_cast<float>(max_commutation_risk);
    analogSignal[OUT_VL80_NB418_COMMUTATION_WARNING_ANY] =
        commutation_warning_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_OVERSPEED_ANY] =
        overspeed_any ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_NB418_MAGNETIC_LOSS_TOTAL_W] =
        static_cast<float>(total_magnetic_loss_w);
    analogSignal[OUT_VL80_NB418_INTERNAL_LOSS_TOTAL_W] =
        static_cast<float>(total_motor_loss_w);
}
