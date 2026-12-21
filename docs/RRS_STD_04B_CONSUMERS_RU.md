# STD-04b1 — consumer audit, STATIC PARTIAL

Pinned upstream 894087875ce9277236f5fa391154b148a6758da1.
- viewer/include/ProcAnimation.h: signed int32 signal_id; viewer/src/ProcAnimation.cpp:52 checks pointer, nonnegative ID and vector size. No 1400 cap here.
- viewer/IO-controller/src/io-controller.cpp:60..71 forwards feedback vector; 324..330 parses XML SignalID as int; control-handler.cpp checks signal_id < feedback_signals->size(). ControlID uint16 separate. Other specialized consumers OPEN.
- sound-manager/src/sound-manager.cpp:115..121 parses int then size_t; VehiclesHandler.cpp:255..257 checks vector bounds.
- Current cfg/vehicles/vl80s/vl80s.xml selects SoundDir vl60 and AnimationsConfigDir vl60k. Local data/sounds/vl80/sounds.xml empty Config. Do not edit upstream shared vl60 resources. Pinned upstream data/sounds/vl60/sounds.xml uses old IDs including 200..255,260..295,300+. Need dedicated VL80S pack, inventory actual installed beta resources (old OSGT vs current GLTF, vl60k vs vl60). Prior removal of 193 not proven safe for installed resources.
- Imported third_party/ep1m-klub/data/animations/ep1m/CAB1_KLUB_U.xml and CAB2_KLUB_U.xml use 144/145 and club-u-display, ModuleDir and ModuleConfigSubDir ep1m. Not evidence of active VL80S binding. Full display internal indices and publication OPEN.
- tools/rrs-wire-reference/rrs_uncompressed_codec.py already uses uint32 count, MAX_SIGNALS=65536, MAX_FRAME_BYTES=18+8*MAX_SIGNALS, big-endian doubles, validates exact length, defaults to uncompressed request. 2400 within profile; actual tests not run here. C#/ESP32 clients not audited.
- Next STD-04b2: full XML and display consumer inventory, reconcile installed beta resource availability; then STD-04c draft collision-free mapping. No final IDs or code changes. Runtime NOT_RUN.

## STD-04b2a — resource inventory PARTIAL

[RRS_STD_04B_RESOURCE_INVENTORY.csv](RRS_STD_04B_RESOURCE_INVENTORY.csv): 323 upstream VL60 animation XML paths, six XML contents checked, 317 PATH_ONLY. Both Cab1_Kran254 files use 58, both speedometer shaft files 39, Wheel-1/6 use 1/6. Pinned upstream is not installed beta; no claim of complete bindings. Next batch XML inspection and KLUB display internals. No resource or code changes.


## STD-04b2b — PARTIAL

Verified all six VL60 wheel XML IDs 1..6 and roof GV/Pant1/Pant2 IDs 100/101/102. EP1m roof candidates 200/201/202. Inventory 13/323 XML read, 310 PATH_ONLY; reverse index docs/RRS_STD_04B_REVERSE_BINDINGS.csv contains 13 verified bindings only. Imported KLUB display reads EP1m constants directly including SIGNAL_TIME 206 outside 144..199; ALSN 0 white,1 red,2 red-yellow,3 yellow,4 green, FB controls additional green indications. Full display data transfer and installed beta resources OPEN. Next batch cab instruments and switches. No C++/XML changes, runtime NOT_RUN, R5/master/WT32 untouched.


## STD-04b2c — PARTIAL

VL60 cab1 XML verified: controller 53, reversor 51, speed 38, CU pressure 40, FL 48, BC 47, BP 49, ER 50. Inventory 21/323 XML read; 302 PATH_ONLY. Reverse index updated. EP1m preferred; physical scales and per-cab semantics must be preserved.

KLUB acceptance requirement agreed with developer: exact equality of EPK state 181 (1 or 2) gives exclusive active display mode; state 3 satisfies neither. This is consistent with intended single active cab, not a confirmed upstream defect. Display power 144/145 separate. Investigate actual computational authority, EPK electrical/pneumatic interlocks and loss of inter-section connection before integration; inactive cab must not spuriously intervene, but never suppress legitimate safety braking. Do not infer actual interlock from display code. No code/resource changes, runtime NOT_RUN. Next cab electrical gauges and brake handles; R5/master/WT32 untouched.


## STD-04b2d — PARTIAL

Verified VL60 cab1 XML: Kluch_367=54, Kran395-ruk=57, Kran_kombin=56, Amp1=44, Amp2=45, kV_engine=43, kV_input=42, selsin=46. Inventory 29/323 XML read, 294 PATH_ONLY; reverse index refreshed. EP1m candidates 23 (key presence, not automatically equivalent to rotation), 24 (key position), 26 (395),25 (combined),18 (engine current, not both VL80S meters),19 (line voltage). Preserve distinct signed currents and raw diagnostic values; EKG selsin VL60 candidate, no EP1m equivalent established. XML ID verification only, keypoint/scale and installed beta validation OPEN. Next cab switches/lamps or automated bulk extraction. No code/resource changes, runtime NOT_RUN, R5/master/WT32 untouched.


## STD-04b2e — bulk scanner added, execution OPEN

Read-only Python standard-library tool tools/rrs-wire-reference/xml_signal_inventory.py scans XML directories, emits inventory.csv and reverse.csv, reports malformed XML, invalid and out-of-range IDs, returns nonzero on errors or empty scan. Example from repository root: python tools/rrs-wire-reference/xml_signal_inventory.py D:/RRS/RRS-source --directory data/animations/vl60 --directory data/sounds/vl60 --capacity 2400 --output audit-vl60 . Capacity 2400 is a proposed audit threshold, not an approved runtime contract. Scanner handles explicit SignalID elements only; specialized references remain OPEN. Tool committed and reread; execution NOT_RUN, local source checkout unavailable in current environment (GitHub DNS failure). Existing 29/323 verified rows unchanged. Next run synthetic tests and full scan on pinned source checkout, reconcile results, inspect installed beta separately. No locomotive code/resource changes, R5/master/WT32 untouched.


## STD-04b2g — отрицательные адреса анимаций

В проверенной ревизии RRS 894087875ce9277236f5fa391154b148a6758da1, viewer/src/ProcAnimation.cpp, anim_step проверяет signal_id >= 0 и границу массива. При отсутствии допустимой привязки server_signal остаётся 0; фиксированные анимации выходят раньше. SignalID=-1 для обычных анимаций классифицировать UNBOUND, не выделять новый адрес. Не распространять автоматически на звуки и специальные модули. По предыдущему локальному разбору архива прочитаны 323/323 XML ВЛ60, 10 резервных привязок -1; сверка архива с закреплённой ревизией и публикация CSV ещё OPEN. На GitHub ранее подтверждены 29 XML. Следующий этап: сверка и публикация реестров, затем звуки. Код и ресурсы не изменены; runtime NOT_RUN. R5 не менять.


## STD-04b2h — реестр ресурсов ВЛ60

Опубликованы 323 привязки XML из локального архива ресурсов: 29 ранее проверенных по закреплённой ревизии совпали по ID, 284 ARCHIVE_READ, 10 UNBOUND (-1). Обратный реестр: 313 привязок, 229 различных неотрицательных ID. Источник архива не подтверждён полностью по SHA; перенос выполнен по сортированному списку путей, полное побайтовое сравнение с upstream OPEN. Реестры: docs/RRS_STD_04B_RESOURCE_INVENTORY.csv (0f92761), docs/RRS_STD_04B_REVERSE_BINDINGS.csv (03289c2). Это аудит ресурсов ВЛ60, не новая адресация ВЛ80С. Код, ресурсы, R5 не изменены. Следующий этап STD-04b3 — звуковые привязки; runtime NOT_RUN.


## STD-04b3 — звуковые ресурсы ВЛ60

Закреплённая ревизия RRS 894087875ce9277236f5fa391154b148a6758da1, data/sounds/vl60/sounds.xml: 223 Sound, 222 уникальных ID, 55 Loop=1. ID420 два пространственных источника пескоподачи, сохранять обе записи. Реестр docs/RRS_STD_04B_VL60_SOUND_BINDINGS.csv (e96b7b5). Числовые пересечения с декларациями: {"VL80S_LEGACY":85,"VL80S_OUT":23,"EP1M":218,"VL60":222}; docs/RRS_STD_04B_SOUND_NUMERIC_OVERLAPS.csv (cbbc120). Пересечение не означает семантическое соответствие. Например VL60 247 щелчок подсветки приборов, VL80S 247 звук МВ1. Предлагается отдельная конфигурация звуков ВЛ80С, общие ресурсы ВЛ60 не менять. Сохранять packed sound_state_t и пространственные источники; ЭП1м приоритет. WAV, установленная beta, фактическое воспроизведение и XML ЭП1м ещё OPEN. Следующий этап STD-04b3b — ресурсы ЭП1м и семантическая сверка. Код/ресурсы/R5 не изменены, runtime NOT_RUN.

## STD-04b3b — ресурсы ЭП1м и пересечения с ВЛ80С

Проверен [sounds.xml ЭП1м](https://github.com/alexval2014/RRS_ep1m_Cockpit/blob/471ff31e087970f61b6f76b828763c627ea53248/data/sounds/ep1m/sounds.xml) в закреплённой ревизии примера интеграции. Результат: 312 пространственных записей, 311 уникальных SignalID, 115 записей с Loop=1. ID 682 оставлен двумя записями: один номер не означает один источник. Автоматическая сверка с 975 строками снимка DOC-02b7 нашла 222 разных совпадающих номера; все относятся к OUT ВЛ80С. Это числовые пересечения, не текущие runtime-конфликты.

- [Реестр ЭП1м](RRS_STD_04B_EP1M_SOUND_BINDINGS.csv) сохраняет порядок и все восемь полей XML.
- [Пересечения ЭП1м ↔ ВЛ80С](RRS_STD_04B_EP1M_VL80S_SOUND_OVERLAPS.csv) содержат фактические номера, WAV и символы снимка ВЛ80С; тест на смысловое соответствие не заменяют.
- Контрольные примеры: 401 — тифон ЭП1м / скорость в км/ч ВЛ80С; 454 — свисток ЭПК / МВ2 щитка 224; 596 — включение ГВ / команда маслонасоса.
- Следующий этап STD-04c: сверить актуальные writer/consumer C++ и XML, предложить непересекающиеся адреса. Наличие WAV в установленной beta и воспроизведение не подтверждались; код и ресурсы не изменены.
