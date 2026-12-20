# RRS110 upstream baseline build

## RRS110-00.4 — Linux baseline captured / BUILD_FAIL

Run [50625122095](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50625122095), tested SHA 99d8dd9db51c2b970c7df1e2eca1731d2c84c410, upstream 894087875ce9277236f5fa391154b148a6758da1. Configure PASS; compile FAIL; artifact upload PASS. 48 compiler diagnostics captured. Old control API and pneumatic hose/cock geometry API. KLUB OFF; Windows/Debian/EP1M control and runtime NOT_RUN. Baseline evidence captured; 00.4 PARTIAL (platform checks pending), G0 OPEN. Next independent RRS110-01.1 API inventory; no production fixes yet.

## Built targets reported by compiler

- core_autogen_timestamp_deps
- CfgReader_autogen_timestamp_deps
- filesystem_autogen_timestamp_deps
- Journal_autogen_timestamp_deps
- physics_autogen_timestamp_deps
- solver_autogen_timestamp_deps
- core_autogen
- CfgReader_autogen
- filesystem_autogen
- Journal_autogen
- physics_autogen
- solver_autogen
- CfgReader
- filesystem
- Journal
- physics
- core
- network_autogen_timestamp_deps
- io-controller_autogen_timestamp_deps
- solver
- device_autogen_timestamp_deps
- network_autogen
- io-controller_autogen
- device_autogen
- network
- io-controller
- rrs-vl80-tcp-probe_autogen_timestamp_deps
- rrs-vl80-tcp-probe_autogen
- device
- vehicle_autogen_timestamp_deps
- vl80-equipment_autogen_timestamp_deps
- vl80-iocontroller_autogen_timestamp_deps
- vehicle_autogen
- vl80-equipment_autogen
- vl80-iocontroller_autogen
- rrs-vl80-tcp-probe
- vehicle
- vl80-iocontroller
- joint-vl80-sme_autogen_timestamp_deps
- joint-vl80-sme_autogen
- vl80-equipment
- vl80s_autogen_timestamp_deps
- vl80s_autogen
- joint-vl80-sme

## Compiler diagnostics

```text
vl80s/src/vl80s-step-brakes-control.cpp:17:62: error: ‘pressed_keys’ was not declared in this scope
vl80s/src/vl80s-step-brakes-control.cpp:17:77: error: ‘control_signals’ was not declared in this scope
vl80s/src/vl80s-step-brakes-control.cpp:50:43: error: ‘CS_BRAKE_CRANE’ was not declared in this scope
vl80s/src/vl80s-step-brakes-control.cpp:72:43: error: ‘CS_LOCO_CRANE’ was not declared in this scope
vl80s/src/vl80s-step-brakes-control.cpp:76:60: error: ‘CS_RELEASE_VALVE’ was not declared in this scope
vl80s/src/vl80s-step-brakes-control.cpp:125:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-brakes-control.cpp:125:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-brakes-control.cpp:126:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-brakes-control.cpp:126:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-brakes-control.cpp:142:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-brakes-control.cpp:142:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-brakes-control.cpp:143:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-brakes-control.cpp:143:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-brakes-control.cpp:149:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-brakes-control.cpp:149:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-brakes-control.cpp:150:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-brakes-control.cpp:150:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-brakes-equipment.cpp:26:32: error: ‘pressed_keys’ was not declared in this scope
vl80s/src/vl80s-step-brakes-equipment.cpp:26:47: error: ‘control_signals’ was not declared in this scope
vl80s/src/vl80s-step-brakes-equipment.cpp:73:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-brakes-equipment.cpp:73:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-brakes-equipment.cpp:74:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-brakes-equipment.cpp:74:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-brakes-equipment.cpp:79:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-brakes-equipment.cpp:79:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-brakes-equipment.cpp:80:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-brakes-equipment.cpp:80:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-controls.cpp:14:35: error: ‘control_inputs’ was not declared in this scope
vl80s/src/vl80s-step-controls.cpp:17:15: error: ‘control_inputs’ was not declared in this scope
vl80s/src/vl80s-step-controls.cpp:169:41: error: ‘control_inputs’ was not declared in this scope
vl80s/src/vl80s-step-controls.cpp:173:14: error: ‘control_inputs’ was not declared in this scope
vl80s/src/vl80s-step-couplings.cpp:26:31: error: ‘pressed_keys’ was not declared in this scope
vl80s/src/vl80s-step-couplings.cpp:26:46: error: ‘control_signals’ was not declared in this scope
vl80s/src/vl80s-step-pneumo-supply.cpp:55:31: error: ‘pressed_keys’ was not declared in this scope
vl80s/src/vl80s-step-pneumo-supply.cpp:55:46: error: ‘control_signals’ was not declared in this scope
vl80s/src/vl80s-step-pneumo-supply.cpp:134:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-pneumo-supply.cpp:134:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-pneumo-supply.cpp:135:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-pneumo-supply.cpp:135:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-pneumo-supply.cpp:140:18: error: ‘class PneumoHose’ has no member named ‘setCoord’; did you mean ‘setControl’?
vl80s/src/vl80s-step-pneumo-supply.cpp:140:81: error: ‘class PneumoAngleCock’ has no member named ‘getShiftCoord’
vl80s/src/vl80s-step-pneumo-supply.cpp:141:18: error: ‘class PneumoHose’ has no member named ‘setShiftSide’
vl80s/src/vl80s-step-pneumo-supply.cpp:141:49: error: ‘class PneumoAngleCock’ has no member named ‘getShiftSide’
vl80s/src/vl80s-step-power-control-circuit.cpp:41:29: error: ‘pressed_keys’ was not declared in this scope
vl80s/src/vl80s-step-power-control-circuit.cpp:41:44: error: ‘control_signals’ was not declared in this scope
vl80s/src/vl80s-step-sme.cpp:93:26: error: ‘pressed_keys’ was not declared in this scope
vl80s/src/vl80s-step-sme.cpp:93:41: error: ‘control_signals’ was not declared in this scope
vl80s/src/vl80s.cpp:16:5: error: ‘pressed_keys_by_cabine’ was not declared in this scope
```
