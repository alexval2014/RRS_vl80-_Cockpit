#include <vl80-iocontroller.h>
#include <vl80-controls.h>
#include <km-84.h>
#include <core/get_module.h>

#include <cmath>

VL80IOController::VL80IOController() : IOController(nullptr)
{
}

void VL80IOController::init()
{
    IOController::init();

    auto h = control_handlers[CAB1].getByKey1(CTRL_REVERS_INSERTION);
    if (h) revers_holder = h.value();

    h = control_handlers[CAB1].getByKey1(CTRL_REVERS_POSITION);
    if (h) revers_handle = h.value();

    h = control_handlers[CAB1].getByKey1(CTRL_KM_MAIN_POSITION);
    if (h) main_handle = h.value();

    h = control_handlers[CAB1].getByKey1(CTRL_KM_BRAKE_SHAFT);
    if (h) brake_handle = h.value();
}

void VL80IOController::step(float t,
                            float dt,
                            const std::vector<float> *server_signals)
{
    IOController::step(t, dt, server_signals);
    keepKM84UiConsistent();
}

void VL80IOController::processKeyboardInput(std::set<uint16_t> &pressed_keys)
{
    (void)pressed_keys;
}

void VL80IOController::keepKM84UiConsistent()
{
    // Не изменяем другие органы искусственно: блокировки выполняет модель.
}

GET_MODULE(VL80IOController)
