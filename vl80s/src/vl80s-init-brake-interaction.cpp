#include "vl80s.h"

#include "vl80-brake-interaction.h"

void VL80s::initBrakeInteraction(const QString &modules_dir,
                                 const QString &custom_cfg_dir)
{
    (void)modules_dir;

    brake_interaction = new VL80BrakeInteraction();
    brake_interaction->read_config(
        "brake-interaction-vl80s",
        custom_cfg_dir);
}
