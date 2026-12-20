# RRS110-01.2 — IOController audit

Upstream 894087875ce9277236f5fa391154b148a6758da1; EP1M 471ff31e087970f61b6f76b828763c627ea53248; VL80S 3a746d4dd5f185942278d885e5c68527acda841a.
Sources: [IOController header](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/viewer/IO-controller/include/io-controller.h), [loader](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/viewer/IO-controller/src/io-controller.cpp), [ControlHandler](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/viewer/IO-controller/include/control-handler.h), [EP1M](https://github.com/maisvendoo/ep1m/blob/471ff31e087970f61b6f76b828763c627ea53248/ep1m-iocontroller/src/ep1m-iocontroller.cpp).

| Contract | VL80S / decision |
|---|---|
| constructor QObject* | IOController(nullptr), compatible |
| init / step(float,float,const vector<float>*) | override, compatible |
| processKeyboardInput(set<uint16_t>&) | override no-op, same as EP1M; base handles keys |
| create_handler(QString,QDomNode,CfgReader&) | inherited; EP1M adds KM35 only |
| control_handlers | protected vector DualKeyHash, CAB1=0 |
| loader lines 101–127 | Toggle/Button/Switcher/Axis supported |
| loader lines 138–268 | CabinesNum, common and value1/value2; signals connected |
| loader lines 335,348,370 | animation map, init feedback, vehicle index |
| loader lines 453–475 | active/common keyboard dispatch then custom hook |
| ControlHandler | processKeyInput/processMouseInput, feedback map, setValueIfChanged, serialize params |
| GET_MODULE | both addons use core/get_module.h |
| CMake | MODULE, io-controller/device/core, no-undefined on Linux; baseline link PASS |
| XML active/inactive | each 57: 39 Toggle,11 Button,5 Switcher,2 Axis; CabinesNum=1 |

VL80S keepKM84UiConsistent intentionally no-op; model owns physical interlocks. EP1M uses UI feedback corrections for panel and EPK keys; do not copy mechanically. Direct TCP clients bypass Viewer, so model validation required. Verify rejected commands, actual feedback, lifecycle ordering, animation mapping and key/mouse behavior at later stages. Current init indexes control_handlers[0] without guard; review lifecycle/guard in 03, not proven defect. ControlHandler serialization includes uint32 params count; external codec audit 06/07. Linux build target vl80-iocontroller PASS in run 50625122095; runtime NOT_RUN.
