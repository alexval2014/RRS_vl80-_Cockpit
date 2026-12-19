#include "vl80s.h"

#include "vl80-ekg-8zh.h"
#include "vl80-fault-model.h"
#include "vl80-trac-transformer.h"

#include <vl80-out-signals.h>

void VL80s::stepTransformerElectricalOutput()
{
    analogSignal[OUT_VL80_TR_PRIMARY_V] =
        static_cast<float>(traction_transformer->getPrimaryVoltage());
    analogSignal[OUT_VL80_TR_PRIMARY_A] =
        static_cast<float>(traction_transformer->getPrimaryCurrent());
    analogSignal[OUT_VL80_TR_PRIMARY_RATED_A] =
        static_cast<float>(traction_transformer->getRatedPrimaryCurrent());
    analogSignal[OUT_VL80_TR_PRIMARY_LOAD_RATIO] =
        static_cast<float>(traction_transformer->getPrimaryLoadRatio());
    analogSignal[OUT_VL80_TR_NOLOAD_A] =
        static_cast<float>(traction_transformer->getNoLoadCurrent());

    analogSignal[OUT_VL80_TR_CORE_LOSS_W] =
        static_cast<float>(traction_transformer->getCoreLoss());
    analogSignal[OUT_VL80_TR_COPPER_LOSS_W] =
        static_cast<float>(traction_transformer->getCopperLoss());
    analogSignal[OUT_VL80_TR_STRAY_LOSS_W] =
        static_cast<float>(traction_transformer->getStrayLoss());
    analogSignal[OUT_VL80_TR_TOTAL_LOSS_W] =
        static_cast<float>(traction_transformer->getTotalLoss());
    analogSignal[OUT_VL80_TR_EFFICIENCY] =
        static_cast<float>(traction_transformer->getEfficiency());

    for (size_t i = 0; i < 2; ++i)
    {
        const size_t base =
            (i == 0)
            ? OUT_VL80_TR_T1_OC_V
            : OUT_VL80_TR_T2_OC_V;

        analogSignal[base + 0] = static_cast<float>(
            traction_transformer->getTractionOpenCircuitVoltage(i));
        analogSignal[base + 1] = static_cast<float>(
            traction_transformer->getTractionLoadedVoltage(i));
        analogSignal[base + 2] = static_cast<float>(
            traction_transformer->getTractionCurrent(i));
        analogSignal[base + 3] = static_cast<float>(
            traction_transformer->getTractionEquivalentResistance(i));
        analogSignal[base + 4] = static_cast<float>(
            traction_transformer->getTractionEquivalentReactance(i));
        analogSignal[base + 5] = static_cast<float>(
            traction_transformer->getTractionCopperLoss(i));
        analogSignal[base + 6] = static_cast<float>(
            traction_transformer->getTractionLoadRatio(i));
        analogSignal[base + 7] = static_cast<float>(
            traction_transformer->getTractionVoltageDrop(i));
        analogSignal[base + 8] = static_cast<float>(
            traction_transformer->getTractionEquivalentImpedance(i));
        analogSignal[base + 9] = static_cast<float>(
            traction_transformer->getTractionEffectiveUkPercent(i));
    }

    analogSignal[OUT_VL80_TR_AUX_OC_V] = static_cast<float>(
        traction_transformer->getOwnNeedsOpenCircuitVoltage());
    analogSignal[OUT_VL80_TR_AUX_LOAD_V] = static_cast<float>(
        traction_transformer->getOwnNeedsVoltage());
    analogSignal[OUT_VL80_TR_AUX_A] = static_cast<float>(
        traction_transformer->getOwnNeedsCurrent());
    analogSignal[OUT_VL80_TR_AUX_NORMAL_A] = static_cast<float>(
        traction_transformer->getOwnNeedsNormalCurrent());
    analogSignal[OUT_VL80_TR_AUX_FAULT_A] = static_cast<float>(
        traction_transformer->getOwnNeedsFaultCurrent());
    analogSignal[OUT_VL80_TR_AUX_REQ_OHM] = static_cast<float>(
        traction_transformer->getOwnNeedsEquivalentResistance());
    analogSignal[OUT_VL80_TR_AUX_XEQ_OHM] = static_cast<float>(
        traction_transformer->getOwnNeedsEquivalentReactance());
    analogSignal[OUT_VL80_TR_AUX_CU_W] = static_cast<float>(
        traction_transformer->getOwnNeedsCopperLoss());
    analogSignal[OUT_VL80_TR_AUX_LOAD_RATIO] = static_cast<float>(
        traction_transformer->getOwnNeedsLoadRatio());
    analogSignal[OUT_VL80_TR_AUX_SHORT_ACTIVE] =
        traction_transformer->isOwnNeedsShortActive() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_PRIMARY_FAULT_FLOOR_A] =
        static_cast<float>(fault_model->getPrimaryCurrentFloorA());
    analogSignal[OUT_VL80_TR_PRIMARY_SHORT_ACTIVE] =
        fault_model->isFault(VL80FaultModel::FAULT_TRANSFORMER_PRIMARY_SHORT)
        ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_TR_OIL_PUMP_FAULT] =
        fault_model->isOilPumpFailed() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_TR_INPUT_APPARENT_KVA] =
        static_cast<float>(traction_transformer->getInputApparentPower() / 1000.0);
    analogSignal[OUT_VL80_TR_OUTPUT_ACTIVE_KW] =
        static_cast<float>(traction_transformer->getOutputActivePower() / 1000.0);
    analogSignal[OUT_VL80_TR_EKG_WINDING_MODE] =
        static_cast<float>(main_controller->getWindingMode());
    analogSignal[OUT_VL80_TR_SECTION_V] =
        static_cast<float>(traction_transformer->getSectionVoltage());
    analogSignal[OUT_VL80_TR_EKG_NOM_LEFT_V] =
        static_cast<float>(main_controller->getNominalBranchVoltageLeft());
    analogSignal[OUT_VL80_TR_EKG_NOM_RIGHT_V] =
        static_cast<float>(main_controller->getNominalBranchVoltageRight());
    analogSignal[OUT_VL80_TR_POWERED] =
        traction_transformer->isElectricallyPowered() ? 1.0f : 0.0f;


    // Stage 6.9B: transformer thermal / hydraulic diagnostics.
    analogSignal[OUT_VL80_TR_TH_AMBIENT_C] =
        static_cast<float>(traction_transformer->getAmbientTemperatureC());
    analogSignal[OUT_VL80_TR_TH_PRIMARY_WINDING_C] =
        static_cast<float>(traction_transformer->getPrimaryWindingTemperatureC());
    analogSignal[OUT_VL80_TR_TH_T1_WINDING_C] =
        static_cast<float>(traction_transformer->getTractionWindingTemperatureC(0));
    analogSignal[OUT_VL80_TR_TH_T2_WINDING_C] =
        static_cast<float>(traction_transformer->getTractionWindingTemperatureC(1));
    analogSignal[OUT_VL80_TR_TH_AUX_WINDING_C] =
        static_cast<float>(traction_transformer->getOwnNeedsWindingTemperatureC());
    analogSignal[OUT_VL80_TR_TH_CORE_C] =
        static_cast<float>(traction_transformer->getCoreTemperatureC());
    analogSignal[OUT_VL80_TR_TH_OIL_BULK_C] =
        static_cast<float>(traction_transformer->getOilBulkTemperatureC());
    analogSignal[OUT_VL80_TR_TH_OIL_TOP_C] =
        static_cast<float>(traction_transformer->getOilTopTemperatureC());
    analogSignal[OUT_VL80_TR_TH_RADIATOR_C] =
        static_cast<float>(traction_transformer->getRadiatorTemperatureC());
    analogSignal[OUT_VL80_TR_TH_HOTTEST_WINDING_C] =
        static_cast<float>(traction_transformer->getHottestWindingTemperatureC());

    analogSignal[OUT_VL80_TR_TH_OIL_FLOW_M3H] =
        static_cast<float>(traction_transformer->getOilFlowM3h());
    analogSignal[OUT_VL80_TR_TH_OIL_MASS_FLOW_KGS] =
        static_cast<float>(traction_transformer->getOilMassFlowKgS());
    analogSignal[OUT_VL80_TR_TH_OIL_CIRC_FACTOR] =
        static_cast<float>(traction_transformer->getOilCirculationFactor());
    analogSignal[OUT_VL80_TR_TH_PUMP_READY] =
        traction_transformer->isOilPumpReadyThermal() ? 1.0f : 0.0f;

    analogSignal[OUT_VL80_TR_TH_AIR_FLOW_M3MIN] =
        static_cast<float>(traction_transformer->getRadiatorAirFlowM3Min());
    analogSignal[OUT_VL80_TR_TH_AIR_FACTOR] =
        static_cast<float>(traction_transformer->getRadiatorAirFactor());
    analogSignal[OUT_VL80_TR_TH_TRACTION_AIR_PATH] =
        traction_transformer->isRadiatorTractionAirPath() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_TR_TH_MV3_READY] =
        traction_transformer->isMV3CoolingReady() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_TR_TH_MV4_READY] =
        traction_transformer->isMV4CoolingReady() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_TR_TH_RADIATOR_UA_WK] =
        static_cast<float>(traction_transformer->getRadiatorUA_WPerK());

    analogSignal[OUT_VL80_TR_TH_WINDING_TO_OIL_W] =
        static_cast<float>(traction_transformer->getWindingToOilHeatW());
    analogSignal[OUT_VL80_TR_TH_CORE_TO_OIL_W] =
        static_cast<float>(traction_transformer->getCoreToOilHeatW());
    analogSignal[OUT_VL80_TR_TH_RADIATOR_AIR_W] =
        static_cast<float>(traction_transformer->getRadiatorAirHeatW());
    analogSignal[OUT_VL80_TR_TH_TANK_AMBIENT_W] =
        static_cast<float>(traction_transformer->getTankAmbientHeatW());

    analogSignal[OUT_VL80_TR_TH_R_PRIMARY_FACTOR] =
        static_cast<float>(traction_transformer->getPrimaryResistanceMultiplier());
    analogSignal[OUT_VL80_TR_TH_R_T1_FACTOR] =
        static_cast<float>(traction_transformer->getTractionResistanceMultiplier(0));
    analogSignal[OUT_VL80_TR_TH_R_T2_FACTOR] =
        static_cast<float>(traction_transformer->getTractionResistanceMultiplier(1));
    analogSignal[OUT_VL80_TR_TH_R_AUX_FACTOR] =
        static_cast<float>(traction_transformer->getOwnNeedsResistanceMultiplier());

    analogSignal[OUT_VL80_TR_TH_OIL_OVER85] =
        traction_transformer->isOilOver85C() ? 1.0f : 0.0f;
    analogSignal[OUT_VL80_TR_TH_OIL_OVER95] =
        traction_transformer->isOilOver95C() ? 1.0f : 0.0f;
}
