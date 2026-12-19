#include <km-84.h>
#include <algorithm>
#include <cmath>

//------------------------------------------------------------------------------
// Absolute physical position of KM-84 brake shaft from native RRS control input.
// level = 0.0 ... 1.0 corresponds to 0 ... BrakeShaftMaxAngle.
//
// Discrete detents 0/P/PT are selected by the midpoints between configured
// shaft angles. From position T onward the remainder is continuous.
//------------------------------------------------------------------------------
void ControllerKM84::setBrakeHandleLevel(double level)
{
    if (!std::isfinite(level)) return;
    const double normalized = std::clamp(level, 0.0, 1.0);
    const double angle = normalized * brake_shaft_angle_max;

    const double border_0_P =
        0.5 * (bs_angles[BRAKE_POS_0] + bs_angles[BRAKE_POS_P]);

    const double border_P_PT =
        0.5 * (bs_angles[BRAKE_POS_P] + bs_angles[BRAKE_POS_PT]);

    const double border_PT_T =
        0.5 * (bs_angles[BRAKE_POS_PT] + bs_angles[BRAKE_POS_T]);

    if (angle < border_0_P)
    {
        setBrakeHandlePos(BRAKE_POS_0);
        return;
    }

    if (angle < border_P_PT)
    {
        setBrakeHandlePos(BRAKE_POS_P);
        return;
    }

    if (angle < border_PT_T)
    {
        setBrakeHandlePos(BRAKE_POS_PT);
        return;
    }

    const double continuous_range =
        std::max(brake_shaft_angle_max - bs_angles[BRAKE_POS_T], 1.0e-9);

    const double t_level = std::clamp(
        (angle - bs_angles[BRAKE_POS_T]) / continuous_range,
        0.0,
        1.0);

    setBrakeHandlePos(BRAKE_POS_T, t_level);
}
