#ifndef LEGACY_KEY_DEVICE_H
#define LEGACY_KEY_DEVICE_H

#include <device.h>
#include <key-symbols.h>

// Совместимый базовый класс для аппаратов старого vl80.
// Логика органов управления не меняется: восстанавливаем прежние
// getKeyState()/isShift()/isControl()/isAlt() поверх Device::pressed_keys.
class LegacyKeyDevice : public Device
{
public:
    using Device::Device;
    ~LegacyKeyDevice() override = default;

protected:
    bool getKeyState(uint16_t key) const
    {
        return (pressed_keys != nullptr) && (pressed_keys->count(key) != 0);
    }

    bool isShift() const
    {
        return getKeyState(KEY_Shift_L) || getKeyState(KEY_Shift_R);
    }

    bool isControl() const
    {
        return getKeyState(KEY_Control_L) || getKeyState(KEY_Control_R);
    }

    bool isAlt() const
    {
        return getKeyState(KEY_Alt_L) || getKeyState(KEY_Alt_R);
    }
};

#endif // LEGACY_KEY_DEVICE_H
