#include "vl80-sl2m.h"

#include <algorithm>
#include <cmath>
#include <ctime>

constexpr double VL80_SL2M_Do_i = 1000.0 / 30.0 / Physics::PI;
constexpr double VL80_SL2M_ip = 2.0 / VL80_SL2M_Do_i;

VL80SL2M::VL80SL2M(QObject *parent) : Device(parent)
{
    random_value = static_cast<std::uint8_t>(std::time(nullptr) & 0xFF);
}

void VL80SL2M::setOmega(double value)
{
    omega = value;
}

void VL80SL2M::setWheelDiameter(double d)
{
    r_wheel = d / 2.0;
}

double VL80SL2M::getVelocity() const
{
    return velocity;
}

float VL80SL2M::getArrowPos() const
{
    return static_cast<float>(velocity) / max_speed;
}

float VL80SL2M::getShaftPos() const
{
    return static_cast<float>(getY(SHAFT_ANGLE) / 2.0 / Physics::PI);
}

sound_state_t VL80SL2M::getSoundState(size_t idx) const
{
    (void) idx;
    return sound_state_t(velocity >= speed_begin_sound);
}

float VL80SL2M::getSoundSignal(size_t idx) const
{
    (void) idx;
    return sound_state_t::createSoundSignal(velocity >= speed_begin_sound);
}

std::uint8_t VL80SL2M::random_next()
{
    random_value = static_cast<std::uint8_t>((101 * random_value + 103) & 0xFF);
    return random_value;
}

void VL80SL2M::preStep(state_vector_t &Y, double t)
{
    (void)t;

    while (Y[VELOCITY_CURRENTSEGMENT] > max_speed)
        Y[VELOCITY_CURRENTSEGMENT] -= velocity_segment_step;

    velocity = std::max(Y[VELOCITY_CURRENTSEGMENT],
                        velocity_previous_segment);

    if (Y[TIMER_NEXT_SEGMENT] >= cycle_time)
    {
        Y[TIMER_NEXT_SEGMENT] = 0.0;

        double step_num =
            std::round(Y[VELOCITY_CURRENTSEGMENT] / velocity_segment_step);

        if ((velocity_random_plus || velocity_random_minus) &&
            (step_num > 1.0))
        {
            random_next();

            if (random_value < velocity_random_minus)
                step_num -= 1.0;
            else if (random_value > (255 - velocity_random_plus))
                step_num += 1.0;
        }

        velocity_previous_segment = step_num * velocity_segment_step;
        Y[VELOCITY_CURRENTSEGMENT] = 0.0;
    }
}

void VL80SL2M::ode_system(const state_vector_t &Y,
                          state_vector_t &dYdt,
                          double t)
{
    (void)Y;
    (void)t;

    const double r_calc = use_nominal_diameter ? r_nominal : r_wheel;

    dYdt[SHAFT_ANGLE] = omega * r_calc * VL80_SL2M_ip;
    dYdt[VELOCITY_CURRENTSEGMENT] =
        std::abs(omega) * r_calc / cycle_time;
    dYdt[TIMER_NEXT_SEGMENT] = 1.0;
}

void VL80SL2M::load_config(CfgReader &cfg)
{
    const QString secName = "Device";

    double tmp = 0.0;
    int random_shift = 0;

    cfg.getDouble(secName, "MaxSpeed", tmp);
    if (tmp > Physics::ZERO)
        max_speed = tmp / Physics::kmh;

    tmp = 0.0;
    cfg.getDouble(secName, "SpeedStep", tmp);
    if (tmp > Physics::ZERO)
        velocity_segment_step = tmp / Physics::kmh;

    tmp = 0.0;
    cfg.getDouble(secName, "SoundSpeed", tmp);
    if (tmp > Physics::ZERO)
        speed_begin_sound = tmp / Physics::kmh;

    tmp = 0.0;
    cfg.getDouble(secName, "CycleTime", tmp);
    if (tmp > Physics::ZERO)
        cycle_time = tmp;

    tmp = 0.0;
    cfg.getDouble(secName, "WheelNominalDiameter", tmp);
    if (tmp > Physics::ZERO)
        r_nominal = tmp / 2.0;

    cfg.getBool(secName, "UseNominalDiameter", use_nominal_diameter);

    cfg.getInt(secName, "VelocityRandomPlus", random_shift);
    if ((random_shift > 0) && (random_shift <= 100))
        velocity_random_plus = static_cast<std::uint8_t>(random_shift);

    random_shift = 0;
    cfg.getInt(secName, "VelocityRandomMinus", random_shift);
    if ((random_shift > 0) && (random_shift <= 100))
        velocity_random_minus = static_cast<std::uint8_t>(random_shift);
}
