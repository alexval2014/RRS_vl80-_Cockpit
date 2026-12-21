#ifndef     SHIELD_226_H
#define     SHIELD_226_H

#include    <electric-module.h>
#include    <trigger.h>

//------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------
class Shield_226 : public ElectricModule
{
public:
    void setExternalControl(bool state) { external_control = state; }

    Shield_226(size_t input_wires_num = 1,
               size_t output_wires_num = 1,
               QObject *parent = Q_NULLPTR);

    ~Shield_226();

    enum
    {
        TUMBLERS_NUM = 3,
        TUMBLER_COMPRESSOR = 0,
        TUMBLER_FAN2 = 1,
        TUMBLER_FAN4 = 2,
    };

    enum S226_InputWires
    {
        INPUTS_NUM = 3,
        N010 = 0,
        N512 = 1,
        N514 = 2
    };

    enum S226_OutputWires
    {
        OUTPUTS_NUM = 3,
        N104 = 0,
        N128 = 1,
        N132 = 2
    };

    /// Задать положение тумблера из внешнего IOController
    void setTumblerState(size_t idx, bool state)
    {
        if (idx >= tumbler.size())
            return;

        if (tumbler[idx].getState() == state) return;
        state ? tumbler[idx].set() : tumbler[idx].reset();
    }

    /// Вернуть положение тумблеров
    float getTumblerPos(size_t idx) const
    {
        if (idx >= tumbler.size())
        {
            return 0.0f;
        }

        return static_cast<float>(tumbler[idx].getState());
    }

    /// Native sound event of the actual control state (ON/OFF).
    float getTumblerSoundSignal(size_t idx, size_t event) const
    {
        if (idx >= tumbler.size())
            return 0.0f;
        if (event != Trigger::ON_SOUND && event != Trigger::OFF_SOUND)
            return 0.0f;
        return tumbler[idx].getSoundSignal(event);
    }

private:
    bool external_control = false;

    // Тумблеры на щитке
    std::array<Trigger, TUMBLERS_NUM> tumbler;

    void preStep(state_vector_t &Y, double t) override;

    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;

    void load_config(CfgReader &cfg) override;

    void stepKeysControl(double t, double dt) override;
};

#endif // SHIELD_226_H
