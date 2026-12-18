#ifndef VL80_IO_CONTROLLER_H
#define VL80_IO_CONTROLLER_H

#include <io-controller.h>

// Viewer-side adapter only. Real hardware connects directly to RRS TCP.
class VL80IOController : public IOController
{
public:
    VL80IOController();
    ~VL80IOController() = default;

    void init() override;
    void step(float t, float dt, const std::vector<float> *server_signals) override;

private:
    enum { CAB1 = 0, CABS_NUM = 1 };

    ControlHandler *revers_holder = nullptr;
    ControlHandler *revers_handle = nullptr;
    ControlHandler *main_handle = nullptr;
    ControlHandler *brake_handle = nullptr;

    void processKeyboardInput(std::set<uint16_t> &pressed_keys) override;
    void keepKM84UiConsistent();
};

#endif
