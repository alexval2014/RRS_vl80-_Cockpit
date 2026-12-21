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

## M01-I07.6 — тела обработчиков

Снимок исходников рабочей ветки. Наличие тела не доказывает вызов в runtime.

### km-84
```cpp
::stepKeysControl(double t, double dt)
{
    if (pressed_keys == nullptr)
        return;

    // Главная рукоятка на себя
    if (getKeyState(KEY_A))
    {
        if (!main_shaft_timer->isStarted())
        {
            main_shaft_dir = 1;
            main_shaft_timer->start();
        }
    }
    else
    {
        if (main_shaft_dir > 0)
            main_shaft_timer->stop();

        // Самовозврат из положения АП
        if (main_pos == POS_AP)
        {
            setMainHandlePos(POS_RP);
        }
    }

    // Главная рукоятка от себя
    if (getKeyState(KEY_D))
    {
        // Ctrl - быстрый возврат в нулевую позицию
        if (isControl())
        {
            setMainHandlePos(POS_0);
        }
        else
        {
            if (!main_shaft_timer->isStarted())
            {
                main_shaft_dir = -1;
                main_shaft_timer->start();
            }
        }
    }
    else
    {
        if (main_shaft_dir < 0)
            main_shaft_timer->stop();

        // Самовозврат из положения БВ
        if (main_pos == POS_BV)
        {
            setMainHandlePos(POS_0);
        }
    }

    // Реверсивка от себя
    if (getKeyState(KEY_W))
    {
        if (isShift() && (!isControl()))
        {
            // Shift - вставляем реверсивку
            insertReversHandle(true);
        }
        else
        {
            if (isControl())
            {
                // Ctrl - извлекаем реверсивку
                insertReversHandle(false);
            }
            else
            {
                if (is_revers_handle.getState())
                {
                    if (!revers_shaft_timer->isStarted())
                    {
                        revers_shaft_dir = 1;
                        revers_shaft_timer->start();
                    }
                }
                else
                {
                    revers_shaft_timer->stop();
                }
            }
        }
    }
    else
    {
        if (revers_shaft_dir > 0)
            revers_shaft_timer->stop();
    }

    // Реверсивка на себя
    if (getKeyState(KEY_S) && is_revers_handle.getState())
    {
        // Ctrl - быстрый возврат в нулевую позицию
        if (isControl())
        {
            setReversHandlePos(REVERS_POS_0);
        }
        else
        {
            if (!revers_shaft_timer->isStarted())
            {
                revers_shaft_dir = -1;
                revers_shaft_timer->start();
            }
        }
    }
    else
    {
        if (revers_shaft_dir < 0)
            revers_shaft_timer->stop();
    }

    // Тормозная рукоятка на себя
    if (getKeyState(KEY_Q))
    {
        if (!brake_shaft_timer->isStarted())
        {
            brake_shaft_dir = 1;
            brake_shaft_timer->start();
        }
    }
    else
    {
        if (brake_shaft_dir > 0)
            brake_shaft_timer->stop();
    }

    // Тормозная рукоятка от себя
    if (getKeyState(KEY_E))
    {
        // Ctrl - быстрый возврат в нулевую позицию
        if (isControl())
        {
            setBrakeHandlePos(BRAKE_POS_0);
        }
        else
        {
            if (!brake_shaft_timer->isStarted())
            {
                brake_shaft_dir = -1;
                brake_shaft_timer->start();
            }
        }
    }
    else
    {
        if (brake_shaft_dir < 0)
            brake_shaft_timer->stop();
    }    
}
```

### shield-223
```cpp
::stepKeysControl(double t, double dt)
{
    if (external_control) return;
    if (pressed_keys == nullptr)
        return;

    // Выключение ГВ
    if (getKeyState(KEY_P))
    {
        if (isShift())
        {
            tumbler[TUMBLER_GV_OFF].set();
        }
        else
        {
            tumbler[TUMBLER_GV_OFF].reset();
        }
    }

    // Включение ГВ и возврат защиты реле
    if (getKeyState(KEY_K))
    {
        tumbler[TUMBLER_GV_ON].set();
    }
    else
    {
        tumbler[TUMBLER_GV_ON].reset();
    }

    // Токоприемники
    if (getKeyState(KEY_U))
    {
        if (isShift())
        {
            tumbler[TUMBLER_PANTS].set();
        }
        else
        {
            tumbler[TUMBLER_PANTS].reset();
        }
    }

    // Токоприемник передний
    if (getKeyState(KEY_I))
    {
        if (isShift())
        {
            tumbler[TUMBLER_PANT_FWD].set();
        }
        else
        {
            tumbler[TUMBLER_PANT_FWD].reset();
        }
    }

    // Токоприемник задний
    if (getKeyState(KEY_O))
    {
        if (isShift())
        {
            tumbler[TUMBLER_PANT_BWD].set();
        }
        else
        {
            tumbler[TUMBLER_PANT_BWD].reset();
        }
    }

    // Цепи управления
    if (getKeyState(KEY_J))
    {
        if (isShift())
        {
            tumbler[TUMBLER_CTRL_CIRCUIT].set();
        }
        else
        {
            tumbler[TUMBLER_CTRL_CIRCUIT].reset();
        }
    }
}
```

### shield-224
```cpp
::stepKeysControl(double t, double dt)
{
    if (external_control) return;
    if (pressed_keys == nullptr)
        return;

    // Вспомогательные машины
    if (getKeyState(KEY_T))
    {
        if (isShift())
        {
            tumbler[TUMBLER_AUX_MASHINES].set();
        }
        else
        {
            tumbler[TUMBLER_AUX_MASHINES].reset();
        }
    }

    // Фазоращепитель (НЕ ФИКСИРУЕТСЯ!!! С ВОЗВРАТОМ!!!)
    if (getKeyState(KEY_F) && isShift())
    {
        tumbler[TUMBLER_PHASE_SPLITTER].set();
    }
    else
    {
        tumbler[TUMBLER_PHASE_SPLITTER].reset();
    }

    // Компрессоры
    if (getKeyState(KEY_5))
    {
        if (isShift())
        {
            tumbler[TUMBLER_COMPRESSORS].set();
        }
        else
        {
            tumbler[TUMBLER_COMPRESSORS].reset();
        }
    }

    // Вентилятор 1 (НЕ ФИКСИРУЕТСЯ!!! С ВОЗВРАТОМ!!!)
    if (getKeyState(KEY_1) && isShift())
    {
        tumbler[TUMBLER_FAN1].set();
    }
    else
    {
        tumbler[TUMBLER_FAN1].reset();
    }

    // Вентилятор 2 (НЕ ФИКСИРУЕТСЯ!!! С ВОЗВРАТОМ!!!)
    if (getKeyState(KEY_2) && isShift())
    {
        tumbler[TUMBLER_FAN2].set();
    }
    else
    {
        tumbler[TUMBLER_FAN2].reset();
    }

    // Вентилятор 3 (НЕ ФИКСИРУЕТСЯ!!! С ВОЗВРАТОМ!!!)
    if (getKeyState(KEY_3) && isShift())
    {
        tumbler[TUMBLER_FAN3].set();
    }
    else
    {
        tumbler[TUMBLER_FAN3].reset();
    }

    // Вентилятор 4 (НЕ ФИКСИРУЕТСЯ!!! С ВОЗВРАТОМ!!!)
    if (getKeyState(KEY_4) && isShift())
    {
        tumbler[TUMBLER_FAN4].set();
    }
    else
    {
        tumbler[TUMBLER_FAN4].reset();
    }

    // Сигнализация
    if (getKeyState(KEY_6))
    {
        if (isShift())
        {
            tumbler[TUMBLER_SIGNAL_LIGHTS].set();
        }
        else
        {
            tumbler[TUMBLER_SIGNAL_LIGHTS].reset();
        }
    }

    // Автоматическая подсыпка песка
    if (getKeyState(KEY_7))
    {
        if (isShift())
        {
            tumbler[TUMBLER_SAND_AUTO].set();
        }
        else
        {
            tumbler[TUMBLER_SAND_AUTO].reset();
        }
    }
}
```

### shield-227
```cpp
::stepKeysControl(double t, double dt)
{
    if (external_control) return;
    if (pressed_keys == nullptr)
        return;

    if (getKeyState(KEY_8))
    {
        if (isShift())
        {
            tumbler[TUMBLER_AUX_COMPRESSOR].set();
        }
        else
        {
            tumbler[TUMBLER_AUX_COMPRESSOR].reset();
        }
    }
}
```

### mode-switch
```cpp
::stepKeysControl(double t, double dt)
{

}
```

### power-unit
```cpp
::stepKeysControl(double t, double dt)
{

}
```

### electric-module
```cpp
::stepKeysControl(double t, double dt)
{
    Q_UNUSED(t)
    Q_UNUSED(dt)
}
```

## M01-I07.7 — КМ-84, SOURCE_REVIEWED / PARTIAL

`vl80s-step-controls.cpp:265–269` передаёт 124/128/129/168 в insertReversHandle, setReversHandlePos, setMainHandlePos, setBrakeHandleLevel. `vl80s-step-power-control-circuit.cpp:117–134` сохраняет межсекционную блокировку и отключает legacy. Активный XML: 129 Switcher 0..7, SpringReturnLow=0, High=7, Ctrl+D reset=1; 128 Switcher 0..5 W/S, без явного reset Ctrl+S; 168 Axis 0..1 Speed=0.35 Q/E, без явного reset Ctrl+E. Старый обработчик имеет Ctrl+S и Ctrl+E, таймеры и возврат БВ→0, АП→РП. Эквивалентность штатного обработчика, модификаторов W и повторного применения отклонённых команд OPEN. Не менять физику. Следующий шаг I07.8: проверить pinned upstream Switcher/Axis и оба XML, затем выбрать исправления. Full build/live NOT_RUN.

## M01-I07.8 — SOURCE_REVIEWED / Ctrl+S IMPLEMENTED, CI_PENDING
Pinned upstream 894087875ce9277236f5fa391154b148a6758da1: viewer/IO-controller/src/{switcher,axis,range}-handler.cpp. Switcher spring return increments low index and decrements high index; 129 configuration matches БВ→0 and АП→РП. RangeHandler reads ResetKey/ResetModkey/PositionForReset; Switcher suppresses inc/dec on reset and first modifier-release event. Both XML profiles 128 now Ctrl+S reset=1 (7b84051, e9c30b6). Axis calls RangeHandler then still processes inc/dec; Ctrl+E reset not added until modifier matching and held-key behavior checked. No physical changes. Next I07.9 verify CI, key modifier implementation and Axis reset semantics; runtime NOT_RUN.

## M01-I07.9 — Ctrl+S CI PASS / Ctrl+E IMPLEMENTED
CI on e9c30b6: baseline 50801939068 SUCCESS, control access 50801939026 SUCCESS (workflow conclusions; live keyboard NOT_RUN). Pinned control-handler.cpp isKeyModifier(empty) returns !isAnyModifier; thus Axis ordinary E decrement does not execute while Ctrl held. RangeHandler reset supports Ctrl+E; both XML 168 now ResetKey KEY_E, ResetModkey Ctrl, PositionForReset 0 (c910afc, f7f43a3). Releasing Ctrl before E may resume ordinary decrement, bounded at zero; live behavior OPEN. No physics changes. Next I07.10 add explicit XML reset contract tests and verify CI on final changes.

## M01-I07.11 — reset contract CI PASS / KM84 interlocks SOURCE_REVIEWED
4751fc5: baseline 50803089860 SUCCESS; control access 50803090008 SUCCESS. km-84.cpp setters retain extraction only in neutral, main forced neutral if revers neutral or brake nonzero, revers forced forward if brake nonzero, main nonzero prevents backward departure and forward-to-neutral crossing, brake forced zero unless revers forward and main neutral. Native stepControls reapplies requested values every step; potential delayed acceptance after interlock release remains OPEN, especially SME forced removal. Do not change physical setters or command semantics without behavioral evidence. Next I07.12 inspect native request/observed feedback and SME ordering; full build/live NOT_RUN.

## M01-I07.12 — KM84/SME ordering SOURCE_MISMATCH / runtime OPEN
vl80s.cpp:128,130,132,134 orders stepControls → stepSME → stepCouplings → stepPowerControlCircuit. stepControls:265–269 reapplies requested KM84 values each cycle; stepSME:59–69 emits SME_NO_REVERS_HANDLE based on current insertion; power-control:117–134 subsequently forces brake/main/revers neutral and removes handle if peer inhibit. Thus persistent insertion request can transiently insert and publish inhibit before removal; actual peer dynamics NOT_RUN. vl80s-output.cpp:23–27 publishes observed physical KM84 state, not request; initClientInputSignal at startup is not continuous correction. Next I07.13 construct isolated sequence test, determine whether guard before native insertion using existing peer inhibit is sufficient; do not change SME topology, physics or global step order. Delayed acceptance policy remains OPEN.

## M01-I07.15 — early KM84 routing ISOLATED_CI_VERIFIED
Implementation/test SHA 855224e: control access run 50810155009 job 156805913284 SUCCESS, 60 KM84 +166 SME +5859 hose +100 rod +117 shutoff +33173 anglecock =39475 assertions. Baseline run 50810155055 job 156805914534 SUCCESS, 6/6 CTest, brake latch 12, RT substitution 207 (known defect retained), RT preparation 70. Boundary double, not full mechanical or two-section runtime. Persistent request after inhibit release remains OPEN. Next package: trace shield228 horn/whistle/sand downstream consumers and close I02 where supported; do not block on live tests until full integration. I07 remains partial pending remaining legacy review/live acceptance.

## M01-I02 downstream audit — partial
Verified shield228 actual preStep N014 × button -> N178 whistle, E57 horn, E36 sand; stepControls routes three native buttons, power-control circuit feeds N014 from shield215 and disables legacy. No consumers found in inspected step-power-control-circuit, step-pneumo-supply, step-sme, step-aux-machines, step-safety-devices, step-brakes-equipment, step-traction, signals/output or vl80s.h (EPK whistle is unrelated). Directory listing via fetch_file failed; exhaustive branch inventory not yet obtained. Do not infer absence across repository or invent pneumatic/sound consumers. Next obtain branch file inventory via CI scan of source/config, compare R5 and EP1M; preserve existing physical logic. I02 remains partial.

## I02 — inventory verified / inherited shield225 defect corrected
26dd20f inventory run 50812857240 and baseline 50812857071 SUCCESS. Sound publication in vl80s-sounds.cpp lines 23/24/81 references horn and sand_system (201/202/241); actual actuator command path still OPEN. Shield225 lines 51–55 drive N178 and E57 from TUMBLER_SVISTOK in both current branch and archive/vl80s-r3-r5. Corrected E57 to TUMBLER_TIFON in c937c23, static regression added, CI_PENDING. This is an inherited VL80S source defect, not an upstream RRS API defect. No changes to R5. Next verify CI, locate actual horn/sand actuator declarations and step path, compare EP1M. Full runtime NOT_RUN.

## I02 — inherited shield225 fix CI VERIFIED; actuator integration gap
EA76808 baseline 50813661917 and control access 50813661977 SUCCESS. Direct read vl80s-sounds.cpp confirms 201/202/241 assignments are block-commented; inventory is lexical and includes comments. vl80s.h lacks horn/sand_system declarations. EP1M devel-for-1.10.0 ep1m.h:324/327 declares TrainHorn per cab and shared SandingSystem; step-controls.cpp:189–194 ORs driver/assistant commands separately, 259–261 ORs sand buttons; step-pneumo-supply.cpp:29–30 includes their FL flow. VL80S is section-based; do not copy two-cab topology or bypass N014. Class initialization/config, pressure/flow and adhesion interface must be verified before implementing. No runtime claim. Next locate EP1M init/step actuator code and pinned core APIs; treat missing physical subsystem as separate implementation package, not merely migration of existing input.
