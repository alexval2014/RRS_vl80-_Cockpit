#include "vl80s.h"

#include "vl80-brake-resistor.h"
#include "vl80-fault-model.h"
#include "vl80-line-contactor.h"
#include "vl80-rectifier.h"
#include "vl80-smoothing-reactor.h"
#include "vl80-transition-reactor.h"
#include "vl80-ekg-8zh.h"

void VL80s::initFaultModel(const QString &modules_dir,
                           const QString &custom_cfg_dir)
{
    (void)modules_dir;

    fault_model = new VL80FaultModel();
    fault_model->read_config(
        "fault-model-vl80s",
        custom_cfg_dir);
}

bool VL80s::setInjectedFault(int fault_id,
                             bool active)
{
    return fault_model
        ? fault_model->setInjectedFaultByExternalId(
              fault_id, active)
        : false;
}

bool VL80s::getInjectedFault(int fault_id) const
{
    return fault_model
        ? fault_model->isFaultByExternalId(fault_id)
        : false;
}

void VL80s::stepFaultModel(const double &t,
                           const double &dt)
{
    using F = VL80FaultModel;

    fault_model->setEKGTransitionState(
        main_controller->isTransitionPosition());

    fault_model->setEKGMotionRequested(
        main_controller->isMotionRequested());

    fault_model->setResetCommand(
        traction_cmd_gv_return);

    fault_model->step(t, dt);

    // ВУ61/62
    traction_rectifier[VU1]->setFaultMode(
        fault_model->isFault(F::FAULT_VU61_ARM_SHORT)
        ? VL80Rectifier::FAULT_ARM_SHORT
        : fault_model->isFault(F::FAULT_VU61_ARM_OPEN)
          ? VL80Rectifier::FAULT_ARM_OPEN
          : VL80Rectifier::FAULT_NORMAL);

    traction_rectifier[VU2]->setFaultMode(
        fault_model->isFault(F::FAULT_VU62_ARM_SHORT)
        ? VL80Rectifier::FAULT_ARM_SHORT
        : fault_model->isFault(F::FAULT_VU62_ARM_OPEN)
          ? VL80Rectifier::FAULT_ARM_OPEN
          : VL80Rectifier::FAULT_NORMAL);

    // ПРА
    transition_reactor[VU1]->setFaultMode(
        fault_model->isFault(F::FAULT_PRA_LEFT_SHORT)
        ? VL80TransitionReactor::FAULT_SHORT
        : fault_model->isFault(F::FAULT_PRA_LEFT_OPEN)
          ? VL80TransitionReactor::FAULT_OPEN
          : VL80TransitionReactor::FAULT_NORMAL);

    transition_reactor[VU2]->setFaultMode(
        fault_model->isFault(F::FAULT_PRA_RIGHT_SHORT)
        ? VL80TransitionReactor::FAULT_SHORT
        : fault_model->isFault(F::FAULT_PRA_RIGHT_OPEN)
          ? VL80TransitionReactor::FAULT_OPEN
          : VL80TransitionReactor::FAULT_NORMAL);

    // РС
    smoothing_reactor[VU1]->setFaultMode(
        fault_model->isFault(F::FAULT_RS55_SHORT)
        ? VL80SmoothingReactor::FAULT_SHORT
        : fault_model->isFault(F::FAULT_RS55_OPEN)
          ? VL80SmoothingReactor::FAULT_OPEN
          : VL80SmoothingReactor::FAULT_NORMAL);

    smoothing_reactor[VU2]->setFaultMode(
        fault_model->isFault(F::FAULT_RS56_SHORT)
        ? VL80SmoothingReactor::FAULT_SHORT
        : fault_model->isFault(F::FAULT_RS56_OPEN)
          ? VL80SmoothingReactor::FAULT_OPEN
          : VL80SmoothingReactor::FAULT_NORMAL);

    // ЛК51..54
    for (size_t i = 0; i < line_contactor.size(); ++i)
    {
        const auto fail_open =
            static_cast<F::Fault>(
                static_cast<size_t>(F::FAULT_LK51_FAIL_OPEN) + i);

        const auto welded =
            static_cast<F::Fault>(
                static_cast<size_t>(F::FAULT_LK51_WELDED) + i);

        line_contactor[i]->setFaultMode(
            fault_model->isFault(welded)
            ? VL80LineContactor::FAULT_WELDED_CLOSED
            : fault_model->isFault(fail_open)
              ? VL80LineContactor::FAULT_FAIL_OPEN
              : VL80LineContactor::FAULT_NORMAL);
    }

    // 46/47
    for (size_t i = 0; i < excitation_contactor.size(); ++i)
    {
        const auto fail_open =
            static_cast<F::Fault>(
                static_cast<size_t>(F::FAULT_K46_FAIL_OPEN) + i);

        const auto welded =
            static_cast<F::Fault>(
                static_cast<size_t>(F::FAULT_K46_WELDED) + i);

        excitation_contactor[i]->setFaultMode(
            fault_model->isFault(welded)
            ? VL80LineContactor::FAULT_WELDED_CLOSED
            : fault_model->isFault(fail_open)
              ? VL80LineContactor::FAULT_FAIL_OPEN
              : VL80LineContactor::FAULT_NORMAL);
    }

    // R11..R14
    for (size_t i = 0; i < brake_resistor.size(); ++i)
    {
        const auto open_fault =
            static_cast<F::Fault>(
                static_cast<size_t>(F::FAULT_R11_OPEN) + i);

        const auto short_fault =
            static_cast<F::Fault>(
                static_cast<size_t>(F::FAULT_R11_SHORT) + i);

        brake_resistor[i]->setFaultMode(
            fault_model->isFault(short_fault)
            ? VL80BrakeResistor::FAULT_SHORT
            : fault_model->isFault(open_fault)
              ? VL80BrakeResistor::FAULT_OPEN
              : VL80BrakeResistor::FAULT_NORMAL);
    }

    main_controller->setDriveStuckFault(
        fault_model->isFault(
            F::FAULT_EKG_DRIVE_STUCK));
}
