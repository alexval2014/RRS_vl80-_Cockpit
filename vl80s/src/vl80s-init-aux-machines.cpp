#include "vl80s.h"

#include "vl80-oil-pump.h"
#include "vl80-transformer-cooling-control.h"
#include "vl80-thermal-relay-trt.h"
#include "vl80-phase-splitter.h"

#include <motor-fan-ac.h>

void VL80s::initAuxMachines(const QString &modules_dir,
                            const QString &custom_cfg_dir)
{
    (void)modules_dir;

    phase_splitter = new VL80PhaseSplitter();
    phase_splitter->read_config(
        "phase-splitter-vl80s",
        custom_cfg_dir);

    for (auto &fan : motor_fans)
    {
        fan = new ACMotorFan();
        fan->read_config(
            "motor-fan-vl80s",
            custom_cfg_dir);

        fan->RegulateSoundByOnOff(false);
        fan->RegulateSoundByPitch(true);
    }

    oil_pump = new VL80OilPump();
    oil_pump->read_config(
        "oil-pump-4tt-63-10",
        custom_cfg_dir);

    transformer_cooling_control = new VL80TransformerCoolingControl();

    // Stage 6.9D: two TRT-121 relays 153/155 protect the 4TT motor.
    trt153 = new VL80ThermalRelayTRT();
    trt155 = new VL80ThermalRelayTRT();
}
