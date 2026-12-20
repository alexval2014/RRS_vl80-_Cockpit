# RRS110-01.4 — electrical and safety API (partial)

Upstream 894087875ce9277236f5fa391154b148a6758da1; VL80S 484f81c3fa1f43afc47200abc48e303e44333c8b.

| Group | Verified source contract | Decision |
|---|---|---|
| CoilALSN | simulator/device/include/ALSN-coil.h: 14 inputs, 1 output, direction +/-1, frequency, code, next signal distance and liter | preserve native topology interface |
| DecoderALSN | ALSN-decoder.h: setCoilSignal, getCode, step, preStep, ode_system, update timer | retain decoding order |
| SpeedMap | speedmap.h: 3 inputs, 4 outputs; current/next km/h, distance m; search direction and distances | preserve native map; verify registration and linkage |
| Profile | simulator/vehicle/include/profile-point.h: railway_coord, inclination, curvature, position, orth/right/up | preserve spatial coordinates |
| ProtectiveDevice | protective-device.h: setU_in, setState, setReturn, setHoldingCoilState, getU_out, getKnifePos, getLampState; 3 sounds | retain GV control and protection chain |
| Sound | common-headers/sound-signal.h: sign on/off, integer pitch percent, fractional volume, +300 per repeat counter increment | retain native float encoding, verify repeated sound and zero semantics |
| PowerUnit / ElectricModule | local headers: PowerUnit 1 input, 2 outputs; ElectricModule inherits LegacyKeyDevice; stepKeysControl and callbacks | inspect legacy key adapter before removing old calls |
| VL80EKG8Zh | local header: 39 mechanical positions, 2 sounds, stepDiscrete/preStep/ode_system | preserve commutation order |
| VL80TracTransformer / DCMotor | local headers: Device callbacks; transformer thermalSubstep | preserve physics and timing |
| VL80SafetyDevice | local header: Device step/preStep/ode_system/load_config | preserve classic safety logic |
| KLUB | vl80s-step-safety-devices.cpp calls SpeedMap, coil, BEL, position, rail coord, velocity, EPK key, RB/RBS | runtime and KLUB ON build not verified |

Remaining detailed EPK header, topology registration, pantograph, local equipment signal sizes and callback ordering, KLUB integration audit. Baseline equipment link PASS with KLUB OFF only. No runtime claims.

## EPK, topology, callback order and KLUB dependencies

- Upstream simulator/device/include/automatic-train-stop.h retains setKeyOn/isKeyOn, setPowered/isPowered, FL/BP pressure and flow, isWhistle, emergency contact, sound overrides. Factory epk150 in VL80S initSafetyDevices; runtime loading not tested.
- Pantograph header retains setState/setUks/setCurrentKindIn, height/Uout/current kind and sound getters. Local pantograph_new still needs detailed comparison.
- Vehicle::addRailwayConnector(Device*,double) retained. VL80S registers coil and optional SpeedMap at length/2; sets direction dir each step. Orientation and actual topology linkage NOT_RUN.
- LegacyKeyDevice reads Device::pressed_keys, which remains a protected std::set<uint16_t>* in devel. Device::setControl accepts one pointer. Removed Vehicle keyboard members are a distinct interface. Preserve local adapter pending explicit input mapping; do not synthesize key presses blindly.
- VL80S step order: Controls -> SME -> Couplings -> PowerControlCircuit -> PneumoSupply -> BrakesControl -> BrakesEquipment -> SafetyDevices -> PowerCircuit -> SignalsOutput -> SoundSignalsOutput -> DebugPrint. Preserve order during API migration; upstream Device callback implementation still to review.
- Safety step: coil -> decoder -> optional KLUB shadow -> SL2M -> classic safety -> physical EPK -> optional diagnostics. Classic safety retains EPK authority; traction uses validated SME command. KLUB has no authority. 110 km/h provisional setting not validated; station map route/topology/stations.conf. No change of safety authority.
- vl80-klub/CMakeLists.txt builds static vl80-klub-core from imported klub.cpp (device/core/CfgReader/filesystem/Qt Core Xml); club-u-display shared with Qt Xml Gui Widgets OpenGL, display/device/core/CfgReader, AUTOMOC/AUTORCC/AUTOUIC. KLUB ON build NOT_RUN.
- Remaining: full local class inventory, upstream Device callback implementation and topology runtime. Static stage PARTIAL.
