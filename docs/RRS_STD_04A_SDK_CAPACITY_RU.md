# STD-04a — SDK capacity, STATIC PARTIAL

Pinned upstream maisvendoo/RRS 894087875ce9277236f5fa391154b148a6758da1.

- simulator/vehicle/include/vehicle.h:325 vector<float>; getAnalogSignal(size_t), getAnalogSignals pointer. vehicle.cpp:419..432 bounds check in getter only.
- common-headers/simulator-update-struct.h:395..498: uint32 count, per-value QDataStream, resize(num), nested QByteArray per vehicle. No fixed 1400/2400 cap in checked methods; deserializer does not explicitly cap count before allocation.
- simulator/model/src/model.cpp:403..420: slotGetVehicleSignals checks vehicle index, writes int vehicle_idx, uint32 count, all values; line 1084 copies vector for viewer.
- viewer/src/VehiclesHandler.cpp:235,255..257 passes vector, sound ID size_t and bounds check. VehicleExterior.cpp:49..67 passes vector to IO and animations; internal animation/IO bounds still OPEN.
- network/include/network-data-types.h and network/src/network-data-types.cpp: uint32 frame size; LZ4 compression for data >250 if allowed and smaller, otherwise uncompressed; original size uint32. Practical limits also Qt/LZ4 int sizes, not unlimited.
- ControlID uint16 in model.cpp:355 is independent of output vector index.
- QDataStream default DoublePrecision for modern Qt: expected 8 bytes per float on wire (no explicit precision override in inspected serializers), verify actual beta packet. RAM 1400*4=5600 vs 2400*4=9600; direct response payload 8+1400*8=11208 vs 8+2400*8=19208, before framing/compression. +71.4% values. At 20 Hz hypothetical 384160 B/s per section before compression, not measured.
- Static conclusion: 2400 plausible without core change, not approved until animation/IO consumers, beta wire capture, multi-section load and boundary tests pass. No code change. Runtime NOT_RUN. Next STD-04b consumers and resources; include old 193 removal and wheel bindings, C# / ESP32 variable count. Preserve archive R5.
