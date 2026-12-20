# RRS110-01.3 — device API audit (partial)
Upstream 894087875ce9277236f5fa391154b148a6758da1; VL80S c0af1e6baffdcee538abfbe184f521b2d34b889d; EP1M 471ff31e087970f61b6f76b828763c627ea53248.

| Group | Contract | Decision |
|---|---|---|
| Device | setControl(set<uint16_t>* keys=nullptr), step(double,double), link/unlink, read_config | migrate obsolete two-argument calls; explicit commands, do not fabricate keys |
| Timer | step(double,double), reset, setTimeout | preserve timing |
| Coupling | setCoord/setVelocity retained, setCouplingAxisPosition/setVehiclePosition available | retain force and coordinate calculations pending geometry audit |
| PneumoHose | setPressure/setFlowCoeff/getFlow retained; setRootPosition/setVehiclePosition | replace obsolete geometry, verify configuration and orientation |
| PneumoAngleCock | open/close, setPipeVolume, setPipePressure, setHoseFlow, getFlowToPipe/getPressureToHose | preserve pneumatic flow and volume; removed geometry getters |
| BrakeCrane | setHandlePosition(int), getHandlePosition, FL/BP pressure/flow | preserve positions and units |
| LocoCrane | setHandlePosition(double), FL/BC/IL pressure/flow | preserve continuous position |
| Joint / wheelsets / factories | detailed audit pending | OPEN |

Evidence: upstream simulator/device/include/{device,timer,coupling,pneumo-hose,pneumo-anglecock,brake-crane,loco-crane}.h. EP1M ep1m/src/ep1m-step-pneumo-supply.cpp and ep1m-step-brakes-equipment.cpp: front hose setVehiclePosition(position,right,orth,up); rear (position,-right,-orth,up). EP1M ep1m-step-couplings.cpp retains setCoord and setVelocity. VL80S vl80s-step-pneumo-supply.cpp:55,125–143 obsolete control and geometry calls. Do not copy EP1M geometry dimensions or coefficients. Verify dir/orientation and local root positions, config/factory lifecycle, port indices, units and wheelset/Joint before closing 01.3. Baseline vl80-equipment and joint-vl80-sme link PASS only. No code changes.

## Completion: factory, Joint, wheel and configuration inventory

| Source / group | Evidence and migration decision |
|---|---|
| vl80s-init-couplings.cpp | LOAD_MODULE(Coupling,...), read_config, forward/backward connectors; core/include/core/load_module.h retains macro and QString overload; check null factory result and installed path in 05 |
| vl80s-init-brakes-control.cpp | LOAD_MODULE BrakeCrane/LocoCrane, read_config before handle initialization; 395 init position minus one, 254 continuous; retain |
| vl80s-init-brakes-equipment.cpp | LOAD_MODULE AirDistributor; BrakeMech two axes per trolley, rk[0], rk[2]; retain |
| vl80s-init-pneumo-supply.cpp | FL front/back, reservoir and valve configuration; preserve flows, coefficients and order |
| JointVL80sme | device-joint.h retains devices, step, read_config/load_config; two connectors, E16/E17 and E27/E28 crossed, disconnect clear; no transport rewrite |
| joint-VL80SME-VL80SME.xml | ModuleDir vl80, ModuleName joint-vl80-sme, initConnectionState=1 |
| joint-IL-IL.xml | joint-pneumo-hose, initConnectionState=1; verify actual installed joint |
| Vehicle.h | num_axis, wheel_omega, rk, J_axis, axis_load, profile_point_data, forward/backward_connectors retained |
| BrakeMech | setAngularVelocity(size_t,double), getBrakeTorque(size_t) N*m; wheel indices 0..3, Q_r[1..4] in step-brakes-equipment; retain |
| cfg/vehicles/vl80s/pneumo-hose-IL.xml | legacy Length=0.71 m, Order=0; new pneumo-hose.cpp loader reads RootPosition/MiddleLength/HeadLength and angles, not Length; migrate state/config with verified geometry |
| pneumo-anglecock-IL.xml | ShiftSide=-0.3 m, ShiftCoord=0.4 m ignored by new anglecock loader; preserve IsOpened, SwitchTime, kPipe, kAtm, K_sound |
| BP/FL/BC | currently read shared config names; upstream vl60k has vehicle-specific geometry; resolve actual search paths and create VL80S-specific configs where necessary; do not copy VL60 dimensions |
| CMake | vl80s links vl80-equipment/vehicle/core; Joint links vehicle/core; baseline Joint link PASS, model FAIL |

Static inventory complete, not runtime acceptance. Geometry dimensions, actual module loading, port pairing and pressure/flow regression remain later-stage checks. No coefficient or source changes.
