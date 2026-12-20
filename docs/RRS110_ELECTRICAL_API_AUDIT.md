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
