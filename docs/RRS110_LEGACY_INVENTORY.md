# Инвентаризация legacy-управления оборудования

Источник: [CI 50799198104](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50799198104), SHA `c7c5c4f7d340904399a835b2f2a4621c292fac13`.

Построчные совпадения, включая объявления и комментарии. Наличие обработчика не доказывает его активность. Удаление LegacyKeyDevice до проверки наследования и полной сборки не допускается.

```text
vl80-equipment/src/electric-module.cpp:76: stepKeysControl: void ElectricModule::stepKeysControl(double t, double dt)
vl80-equipment/src/km-84.cpp:388: stepKeysControl: void ControllerKM84::stepKeysControl(double t, double dt)
vl80-equipment/src/km-84.cpp:390: pressed_keys: if (pressed_keys == nullptr)
vl80-equipment/src/mode-switch.cpp:67: stepKeysControl: void ModeSwitch::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-1.cpp:87: stepKeysControl: void Panel_1::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-2.cpp:65: stepKeysControl: void Panel_2::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-3.cpp:65: stepKeysControl: void Panel_3::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-4.cpp:65: stepKeysControl: void Panel_4::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-5.cpp:65: stepKeysControl: void Panel_5::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-6.cpp:65: stepKeysControl: void Panel_6::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-7.cpp:65: stepKeysControl: void Panel_7::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-8.cpp:65: stepKeysControl: void Panel_8::stepKeysControl(double t, double dt)
vl80-equipment/src/panel-9.cpp:77: stepKeysControl: void Panel_9::stepKeysControl(double t, double dt)
vl80-equipment/src/pneumo-shutoff-valve.cpp:179: stepKeysControl: void PneumoShutoffValve::stepKeysControl(double t, double dt)
vl80-equipment/src/power-unit.cpp:93: stepKeysControl: void PowerUnit::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-210.cpp:128: stepKeysControl: void Shield_210::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-215.cpp:97: stepKeysControl: void Shield_215::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-216.cpp:91: stepKeysControl: void Shield_216::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-223.cpp:104: stepKeysControl: void Shield_223::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-223.cpp:107: pressed_keys: if (pressed_keys == nullptr)
vl80-equipment/src/shield-224.cpp:104: stepKeysControl: void Shield_224::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-224.cpp:107: pressed_keys: if (pressed_keys == nullptr)
vl80-equipment/src/shield-225.cpp:113: stepKeysControl: void Shield_225::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-226.cpp:83: stepKeysControl: void Shield_226::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-227.cpp:95: stepKeysControl: void Shield_227::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-227.cpp:98: pressed_keys: if (pressed_keys == nullptr)
vl80-equipment/src/shield-228.cpp:90: stepKeysControl: void Shield_228::stepKeysControl(double t, double dt)
vl80-equipment/src/shield-229.cpp:77: stepKeysControl: void Shield_229::stepKeysControl(double t, double dt)
vl80-equipment/src/vl80-sme-connector.cpp:88: stepKeysControl: stepKeysControl(t, dt);
vl80-equipment/src/vl80-sme-connector.cpp:118: stepKeysControl: void VL80SME::stepKeysControl(double t, double dt)
vl80-equipment/include/electric-module.h:96: stepKeysControl: virtual void stepKeysControl(double t, double dt);
vl80-equipment/include/km-84.h:305: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/legacy-key-device.h:9: pressed_keys: // getKeyState()/isShift()/isControl()/isAlt() поверх Device::pressed_keys.
vl80-equipment/include/legacy-key-device.h:19: pressed_keys: return (pressed_keys != nullptr) && (pressed_keys->count(key) != 0);
vl80-equipment/include/mode-switch.h:58: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-1.h:179: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-2.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-3.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-4.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-5.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-6.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-7.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-8.h:44: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/panel-9.h:58: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/pneumo-shutoff-valve.h:98: stepKeysControl: void stepKeysControl(double t, double dt);
vl80-equipment/include/power-unit.h:58: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-210.h:132: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-215.h:121: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-216.h:70: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-223.h:105: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-224.h:111: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-225.h:117: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-226.h:80: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-227.h:103: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-228.h:70: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/shield-229.h:62: stepKeysControl: void stepKeysControl(double t, double dt) override;
vl80-equipment/include/vl80-sme-connector.h:51: stepKeysControl: void stepKeysControl(double t, double dt);
vl80-equipment/include/vl80-vuv60.h:17: setControl: void setControl(double value)
```
