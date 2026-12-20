# RRS110-01.1 — Vehicle API audit

Source: [Vehicle](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/vehicle/include/vehicle.h), [container](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/vehicle/include/vehicle-control-signals-container.h), [implementation](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/vehicle/src/vehicle.cpp).
VL80S baseline 1d84c925c9b8578adea259c05c2c9f621bc2d4eb.

| Location | Old usage | New contract / decision |
|---|---|---|
| vl80s-step-controls.cpp:14 | control_inputs.size() | vc_inputs.size() or contains; preserve native_controls_ready |
| :17–18 | QMap find/end | vc_inputs.contains(CAB1,id) then getValue; preserve fallback and existing value validation |
| :25–27 | controlBool >0.5 | retain threshold; getBool is !=0, not equivalent |
| :169 | schema 615 and size 2 | retain schema and vc_inputs.size()==2 |
| :173 | control_inputs[CAB1].contains | vc_inputs.contains(CAB1,id) |
| : initialization calls | initClientInputSignal | unchanged signature Vehicle.h:380; implementation 853–869 checks existence and updates |
| vl80s.cpp:16–17 | pressed_keys_by_cabine resize/shrink | absent active API; remove only after equipment/keyboard audit |
| vl80s.h:696 | CAB1=0 | one cab per section; common slot 1; upstream vehicle.cpp:1043–1088 allocates cabs+1 |
| vl80s.h:711–712 | controlValue/controlBool | retain wrappers |
| Vehicle.h:325 | analogSignal | vector<float> retained |
| Vehicle.h:204 | vc_inputs | public container; private QMap storage |
| Container | getPriority/setPriority, getParamsSize/getParam/setParam | native API, no duplicate state |

Missing input returns 0 from getValue, false from getBool. setValue does not insert absent IDs. Do not bypass priority arbitration or fabricate keyboard state. The remaining old pressed_keys/control_signals usages in equipment step files belong to subsequent audit. No runtime or compile acceptance in this step.
