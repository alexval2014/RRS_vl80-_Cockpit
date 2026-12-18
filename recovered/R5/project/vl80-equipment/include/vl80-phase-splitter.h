#ifndef VL80_PHASE_SPLITTER_H
#define VL80_PHASE_SPLITTER_H

#include <device.h>

class VL80PhaseSplitter : public Device
{
public:
    VL80PhaseSplitter(QObject *parent = nullptr);
    ~VL80PhaseSplitter() override = default;

    void setSupplyVoltage(double value) { U_supply = value; }
    void setAuxMachinesEnabled(bool value) { aux_enabled = value; }
    void setNormalMode(bool value) { normal_mode = value; }
    void setStartCommand(bool value) { start_command = value; }

    bool isPowered() const { return is_powered; }
    bool isReady() const { return is_ready; }
    bool isLatched() const { return run_latch; }

    double getOmega() const { return getY(0); }
    double getGeneratedPhaseVoltage() const { return U_generated; }

    sound_state_t getSoundState(size_t idx = 0) const override;
    float getSoundSignal(size_t idx = 0) const override;

protected:
    void preStep(state_vector_t &Y, double t) override;
    void ode_system(const state_vector_t &Y,
                    state_vector_t &dYdt,
                    double t) override;
    void load_config(CfgReader &cfg) override;

private:
    double Mmax = 48.96;
    double s_kr = 0.022;
    double U_nom = 380.0;
    double omega0 = 157.08;
    double Mxx = 1.5;
    double J = 0.02;
    double omega_ready = 141.4;
    double k_eds = 2.389;
    double U_min_start = 280.0;

    double U_supply = 0.0;
    double U_power = 0.0;
    double U_generated = 0.0;

    bool aux_enabled = false;
    bool normal_mode = false;
    bool start_command = false;
    bool run_latch = false;
    bool is_powered = false;
    bool is_ready = false;

    sound_state_t sound_state;
};

#endif // VL80_PHASE_SPLITTER_H
