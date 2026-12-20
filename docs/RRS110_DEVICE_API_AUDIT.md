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
