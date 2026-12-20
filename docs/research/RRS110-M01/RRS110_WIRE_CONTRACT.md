# RRS110-M01 — независимое исследование

Снимок ВЛ80С: `1ca0f4e0459ab96d31e8b2ac92e6d433942e6b88`. Единственная целевая база RRS: `894087875ce9277236f5fa391154b148a6758da1` (v1.10.0-devel). ЭП1М: `471ff31e087970f61b6f76b828763c627ea53248` (devel-for-1.10.0). Дата 2026-12-20. STATIC = доказано чтением этих исходников; SYNTHETIC = проверен автономный формат; UNIT/LIVE/BUILD не присваиваются без соответствующего запуска. Результат не меняет производственный код, R5, master, WT32, физику, полномочия КЛУБ.

## Source contract (not R3)
Источник [enum](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/include/network-data-types.h#L12), [envelope](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/network-data-types.cpp#L23), [server parse](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L344), [model](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/model/src/model.cpp#L353), [init replay](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L633), [live init](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L850), [priority](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/common-headers/control-priority.h#L9). QDataStream big-endian default, DoublePrecision (model float32 rounded before widening to binary64). No packing C/C++ struct; explicit endian. Qt actual oracle remains NOT_RUN.

| Offset | Uncompressed envelope |
|---:|---|
| 0 | u32 total packet size, includes itself |
| 4 | u8 StructureType |
| 5 | u8 compression=0 |
| 6 | u32 payload size |
| 10 | payload |

Compressed: offset 5=1, offset 6=u32 original payload length, offset 10=u32 compressed block length, offset 14 raw LZ4 block. Total=14+packed_length. Only if data >250 and compression actually smaller; not qCompress or LZ4 frame. Limit allocation before parsing both lengths. Flag other than 0/1 reject. Do not accept special QByteArray null/extended length markers as normal hardware profile. Server can produce an empty QByteArray for nonexistent/out-of-range vehicle; reject empty response as invalid, do not convert to zero measurements.

| Type | payload fields (offset relative to payload) | Payload bytes | Full uncompressed bytes |
|---|---|---:|---:|
| 30 CONTROL | 0 i32 vehicle; 4 i32 cab; 8 u16 ControlID; 10 f64(value); 18 u32 N; 22 f64[N]; 22+8N i8 priority | 23+8N | 33+8N |
| 39 INIT | 0 i32 vehicle; 4 i32 cab; 8 i32 signal_id; 12 f64(value) | 20 | 30 |
| 40 GET | 0 i32 vehicle; 4 i8 flag, optional upstream default=1 | 5 (4 if omitted) | 15 (14 if omitted) |
| 41 FEEDBACK | 0 i32 vehicle; 4 u32 count; 8 f64[count] | 8+8N | 18+8N |
| 42 PRIORITY | 0 i32 vehicle; 4 i8 priority | 5 | 15 |

TYPE30 old R3=29 full bytes, new=33 even with no params. Never transmit old frame to current server: old priority byte is interpreted at params-count position and stream reads are not checked in that branch. TYPE39 differs from documentation's historical number 75; pinned enum=39 and signal_id is signed int32, not u16. Numeric aliases 30/39/40/41/42 verify by enumerating source excluding comment lines. Payload type and address distinct from ControlID and analogSignal index.

TYPE40 **server inversion**: `serialize(compression_allowed == 0)`. To request no compression for this SHA send byte **1**; stock TcpClient API `sendRequestVehicleSignals(vehicle, true)` writes 1. For compression allowed send 0 (old false in probe!). Name local API `request_uncompressed` or `wire_flag` and explain revision-specific semantics; do not silently invert future versions. 1400 values=11208 payload / 11218 full (0x2bd2); validate exact count for selected VL80S profile, not for EP1M or arbitrary stock. NetworkData deserializer uses LZ4_decompress_safe and verifies original size; do not rely on that as memory/timeout guard for untrusted transport.

## Addressing and authority
Vehicle current session model index, not section number or train number; CAB1=0, shared=1; initialize from TYPE39, not from analog outputs. Server replays accumulated init to new connection; later init delivered to clients_for_vehicles_updates; cannot assume all init arrive if no relevant subscription. INIT is command input initialization/correction, not physical ACK. Need select vehicle explicitly and distinguish sessions. Priority lower integer = stronger (0 GOT, 1 HARDWARE, 2 FULL, 3 LIMITED, 4 GUEST). TYPE30 applies if priority <= current; if stronger sets per-control priority; then updates value. Params applied only when incoming size <= registered size, partial update allowed, oversized params do NOT block value assignment. Unknown IDs and invalid values require client validation; model does not enforce arbitrary numeric values. TYPE42 sets priority across whole selected vehicle, no per-control release in observed API; no ACK. Disconnection cleanup [server](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/network/src/tcp-server.cpp#L580) removes socket and subscriptions; do not assume releases vehicle priority. Isolated one-owner test only; never reset all if other owners exist. Use read-only until verified actual readiness and user explicitly authorizes write test in isolated simulation.

## Existing implementation gap
- tools/rrs-vl80-tcp-probe/main.cpp: old command misses quint32 params count; GET false permits compression; accepts any ID 0..65535, no registry; only cab0; no handling of TYPE39; on clean exit sends global priority FULL; one pending request but after timeout retries same vehicle with no request ID, late response indistinguishable.
- feedback.h checks length, count up to 65536, finite, expected vehicle, not VL80S exact count 1400. Preserve invalid/stale quality and time; a malformed sample must not refresh age. Consider per-channel quality separately, no silent zeros.
- tools/rrs-wire-reference R3 codec/test vectors are historical. Preserve as R3, introduce separate rrs110 profile. Current unit suite passing R3 cannot prove new compatibility. Don't alter upstream code.

## Stream contract
TCP is byte stream: buffer prefix u32, wait for exactly total bytes, validate before allocate, consume one frame at a time, support concatenation; max frame/payload/count explicit client-side limits. Reject malformed header/length/null marker/overflow, unknown type policy (skip framed notification or explicit reject; do not lose frame boundary), partial read timeout; do not scan for magic (none). Local limits e.g. 1 MiB frame/decompressed and N<=65536 configurable, params <= registered schema; for selected VL80S N==1400. These are client policies, not protocol constants. Timeout with request pending: because no correlation ID, close session/reselect vehicle rather than reuse ambiguous late reply. Read-only handshake must never send 30 or 42. No automatic command replay on reconnect; release momentary state requires explicit policy test. Use hardware priority only for deliberate write and report observed feedback separately.
 
## Qt oracle
`RRS110_WIRE_VECTORS.tsv` is generated by explicit network-order integers and IEEE doubles rounded via binary32, not production encoder. Compare with C++ Qt producer/consumer in `qt_wire_oracle.cpp`, compile using actual Qt6 and pinned headers. It checks QDataStream and actual network_data_t; this source is research-only. Reproduce in Linux with cloned pinned RRS:
```sh
RRS=/path/to/pinned/RRS
g++ -std=c++17 -fPIC qt_wire_oracle.cpp "$RRS/network/src/network-data-types.cpp" "$RRS/network/src/lz4.c" -I"$RRS/network/include" $(pkg-config --cflags --libs Qt6Core Qt6Network) -o qt_wire_oracle
./qt_wire_oracle RRS110_WIRE_VECTORS.tsv
```
Depending on SDK include/export definitions, compile via actual RRS target; no PASS until execution. No Qt installed in current research execution host. Test raw LZ4 separately using real compressed producer/consumer; no generated compressed packet claims here.

**Результат независимой проверки M01:** Independent Python struct: 8 positive byte comparisons, 5 negative rejection checks PASS; no Qt or live server run. Проверялся отдельный Python struct алгоритм, не рабочий codec; это не заменяет Qt или runtime.
