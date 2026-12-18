#include "vl80s.h"

#include "dc-motor.h"
#include "vl80-ekg-8zh.h"
#include "vl80-line-contactor.h"
#include "vl80-protection-unit.h"
#include "vl80-rectifier.h"
#include "vl80-smoothing-reactor.h"
#include "vl80-trac-transformer.h"
#include "vl80-transition-reactor.h"

#include <protective-device.h>

void VL80s::initTractionPower(const QString &modules_dir,
                              const QString &custom_cfg_dir)
{
    (void)modules_dir;

    main_switch = new ProtectiveDevice();
    main_switch->read_config("main-switch", custom_cfg_dir);

    main_controller = new VL80EKG8Zh();
    main_controller->read_config("ekg-8zh", custom_cfg_dir);

    traction_protection = new VL80ProtectionUnit();
    traction_protection->read_config(
        "traction-protection-vl80s",
        custom_cfg_dir);

    traction_transformer = new VL80TracTransformer();
    traction_transformer->read_config(
        "trac-transformer-vl80s",
        custom_cfg_dir);

    for (auto &v : traction_rectifier)
    {
        v = new VL80Rectifier();
        v->read_config(
            "VUK-4000T-02",
            custom_cfg_dir);
    }

    for (auto &pra : transition_reactor)
    {
        pra = new VL80TransitionReactor();
        pra->read_config(
            "PRA-48",
            custom_cfg_dir);
    }

    for (auto &rs : smoothing_reactor)
    {
        rs = new VL80SmoothingReactor();
        rs->read_config(
            "RS-53",
            custom_cfg_dir);
    }

    for (size_t i = 0; i < traction_motor.size(); ++i)
    {
        traction_motor[i] = new DCMotor();
        traction_motor[i]->read_config(
            "NB-418K6",
            custom_cfg_dir);

        line_contactor[i] =
            new VL80LineContactor();
    }
}
