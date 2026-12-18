#ifndef VL80_SL2M_H
#define VL80_SL2M_H

#include <device.h>
#include <physics.h>

#include <cstdint>

class VL80SL2M : public Device
{
public:
    VL80SL2M(QObject *parent = nullptr);
    ~VL80SL2M() override = default;

    void setOmega(double value);
    void setWheelDiameter(double d);

    double getVelocity() const;
    float getArrowPos() const;
    float getShaftPos() const;

    sound_state_t getSoundState(size_t idx = 0) const override;
    float getSoundSignal(size_t idx = 0) const override;

private:
    enum
    {
        SHAFT_ANGLE,
        VELOCITY_CURRENTSEGMENT,
        TIMER_NEXT_SEGMENT
    };

    double velocity_previous_segment = 0.0;
    double velocity = 0.0;
    double omega = 0.0;

    float velocity_segment_step = 2.5 / Physics::kmh;
    float max_speed = 150.0 / Physics::kmh;
    float speed_begin_sound = 2.0 / Physics::kmh;
    float cycle_time = 1.0;

    float r_wheel = 1.25 / 2.0;
    float r_nominal = 1.18 / 2.0;
    bool use_nominal_diameter = true;

    std::uint8_t velocity_random_plus = 0;
    std::uint8_t velocity_random_minus = 0;
    std::uint8_t random_value = 0;

    std::uint8_t random_next();

    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;
};

#endif // VL80_SL2M_H
