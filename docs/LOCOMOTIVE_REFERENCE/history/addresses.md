# Инвентаризация адресов, XML и ресурсов STD — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [cockpit-address-map.md](../cockpit-address-map.md) · [14-config.md](../14-config.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md -->
## RRS-STD-01 — инвентаризация имён (DRAFT, документация)

База 2e93f47e3f7ac8ccdc8907d838f0cc7c02b71cb4. [Карта](../../../docs/RRS_STD_01_ADDRESS_UNIFICATION_RU.md), коммит e6cd715f99263e233b17f052b0e7e5a3df7a30b2: 78/78 XML-органов ВЛ80С классифицированы: 34 общих кандидата, 24 функциональных аналога с оговоркой, 20 остаточных органов. ЭП1м 471ff31e087970f61b6f76b828763c627ea53248, 74 записи. Проектные имена, не изменение текущих ControlID/SignalID; подтверждённая совместимость VL60 100..167 сохраняется. КЛУБ 144..199 — предложенный общий профиль дисплея; legacy коллизия 193..199 открыта. Следующее в этом отдельном документальном направлении: семантика C++ и ВЛ60, полная карта выходов, решение по версии/адаптеру. Основной следующий этап M01 после I04 (геометрия и оставшиеся native inputs) не заменён. Код, R5/master/WT32 не изменены; runtime не проверялся. Instant — для сверки; Medium — для миграции.

<!-- Источник: CURRENT_CONTEXT.md -->
## RRS-STD-03a — HEADER_INVENTORY_COMPLETE / SEMANTIC_MAP_OPEN

Ветка RRS_vl80_Cockpit, база `ae8d0efb047005e2da3cc5ffa24c844c36948f10`. [Отчёт](../../../docs/RRS_STD_03_ADDRESS_MAP_RU.md), [реестр](../../../docs/RRS_STD_03_SIGNAL_INVENTORY.csv), [crosswalk](../../../docs/RRS_STD_03_SIGNAL_CROSSWALK.csv). 2122 объявления: ВЛ80С 161 legacy + 813 OUT (974 уникальных), ЭП1м 678, ВЛ60 470 (458 уникальных, 12 алиасов). Пересечения ВЛ80С–ЭП1м 381, ВЛ80С–ВЛ60 208. Размер текущего analogSignal=1400; проект диапазонов (не утверждён) 0..699 ЭП1м, 700..1199 аналоги ВЛ60, 1200..1399 остаток, 1400..2379 OUT +1000; ёмкость 2400 требует проверки SDK и миграции клиентов. Следующий документальный этап STD-03b: смысловая карта 161 legacy, затем STD-03c 813 OUT и аудит потребителей. Приоритет ЭП1м, затем ВЛ60, затем ВЛ80С; не менять C++/XML до утверждения карты. STD-AUDIO-01 и RRS-AUX-R01 отложены до завершения адресации. M01-I04 только isolated/static CI PASS, full runtime OPEN; основной M01 геометрия и оставшиеся native inputs не заменён. R5/master/WT32 не затронуты. Medium рекомендуется для смыслового сопоставления; Instant для механической сверки.

<!-- Источник: CURRENT_CONTEXT.md -->
## RRS-STD-03b/c — CANDIDATE_MAP_COMPLETE / SEMANTIC_VALIDATION_OPEN

База документации STD-03b `389b82f5c3f30dda0f35acbebcb67a905e321dbe`, STD-03c `9471c2f4822b77f54e887df7fc914453142a7584`. Рабочая ветка RRS_vl80_Cockpit. [Legacy](../../../docs/RRS_STD_03_LEGACY_SEMANTIC_MAP.csv): 161 строк, 98 кандидатов ЭП1м, 58 ВЛ60, 5 без кандидата. [OUT](../../../docs/RRS_STD_03_OUT_SEMANTIC_MAP.csv): 813 строк, 18 групп, 43 связанных ЭП1м, 15 ВЛ60, 755 сохранить с открытым исследованием. Все 974 исходных ID покрыты, OUT+1000 уникальны в 1400..2379. Это предварительная классификация по заголовкам, не доказанная эквивалентность; FinalID пуст. Следующий STD-03d: проверить writers, шкалы, кабины, неоднозначные соответствия и алиасы, затем SDK и потребителей STD-04. Не считать 755 уникальными для ВЛ80С. C++/XML не изменены, сборка/runtime NOT_RUN. R5/master/WT32 не затронуты. AUX-R01/AUDIO-01 отложены. Medium для семантического аудита.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-03d1 — PARTIAL WRITER AUDIT

[Аудит приборов](../../../docs/RRS_STD_03D_WRITER_AUDIT_RU.md): проверены активные writers ВЛ80С и ЭП1м, различия BC /1.0 vs /1.6, ток abs vs signed, KV2=98 (кандидат ЭП1м 19), валы 7/8 один источник. Следующий STD-03d2: безопасность, лампы, вспомогательные машины, звук; полная проверка потребителей OPEN. CSV кандидатов ещё требует коррекции. C++/XML не изменены, runtime NOT_RUN. R5/master/WT32 не затронуты.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-03d2 — STATIC PARTIAL

Safety/lamp writer audit appended to docs/RRS_STD_03D_WRITER_AUDIT_RU.md. Legacy/OUT lamp and RB aliases confirmed by source, EP1m KLUB 181 bit encoding and 182 lamp number distinct, FR active readiness vs commented inverse, VU BRD trips vs commented fan states. EP1m module polarity and consumer audit OPEN. Next STD-03d3 auxiliary machines; AUX-R01 full model comparison deferred. No code changes, runtime NOT_RUN, CSV corrections pending. R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-03d3 — STATIC PARTIAL

Auxiliary writer audit appended to docs/RRS_STD_03D_WRITER_AUDIT_RU.md. Confirmed command/power/ready/omega channels, cooling aliases, bypass priority and aggregate readiness. Fan loop bounds and physical units implementation remain OPEN. AUX-R01/AUDIO-01 deferred. Next STD-03d4 sound encoding. CSV corrections pending, no code changes, runtime NOT_RUN; R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-03d4 — STATIC PARTIAL

Sound audit appended to docs/RRS_STD_03D_WRITER_AUDIT_RU.md: packed float contract, active vs commented writers, low/high fan pairs, rolling bands, zero vs canonical off, brightness offset observation. Player/resources OPEN. Next STD-03d5 reconcile candidate CSV and evidence. AUX-R01/AUDIO-01 deferred. No code changes, runtime NOT_RUN; R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-03d5 — RECONCILED PARTIAL / STD-04 NEXT

Updated 50 legacy and 49 OUT rows from STD-03d1..4 evidence (commits 72167395e67606472cc30c54857e964ef72ac165, cb0cfdb5c01d292b6bc3002be14c68a2a2435ef4). Coverage remains 161+813; final IDs empty. FORMAT_MATCH means writer format only, not full compatibility. KV2=98 candidate EP1m 19; KV1=99 separate; fan LOW/HIGH not assigned; raw pressures and packed sounds distinct. Remaining candidate rows are not verified. Next STD-04a: inspect pinned RRS SDK signal capacity, serialization, bounds and TCP consumers before selecting address range; STD-04b resource bindings and collisions. No C++/XML changes, runtime NOT_RUN. R5/master/WT32 untouched. AUX-R01/AUDIO-01 deferred.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04a — STATIC PARTIAL

[SDK capacity audit](../../../docs/RRS_STD_04A_SDK_CAPACITY_RU.md): dynamic vector, uint32 count, full vector serialization, LZ4 framing, viewer sound bounds. 2400 plausible, not approved; QDataStream default double precision expected, beta capture OPEN. Next STD-04b animation/IO/resource/TCP consumers and bounds; runtime NOT_RUN. No C++/XML changes; R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b1 — STATIC PARTIAL

[Consumer audit](../../../docs/RRS_STD_04B_CONSUMERS_RU.md): animation/IO/sound bounds checked, reference codec supports variable count up to 65536, current shared vl60 sound and vl60k animation resources require dedicated VL80S pack. Imported KLUB XML 144/145 not active integration proof. Next STD-04b2 full XML/display inventory and installed beta resources. No code changes, runtime NOT_RUN, R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2a — PARTIAL

323 VL60 animation XML paths inventoried in docs/RRS_STD_04B_RESOURCE_INVENTORY.csv; six bindings checked, 317 PATH_ONLY. Next STD-04b2b batch XML binding extraction and KLUB display internals. Installed beta resources OPEN. No code/resource changes, runtime NOT_RUN; R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2b — PARTIAL

Verified all six VL60 wheel XML IDs 1..6 and roof GV/Pant1/Pant2 IDs 100/101/102. EP1m roof candidates 200/201/202. Inventory 13/323 XML read, 310 PATH_ONLY; reverse index docs/RRS_STD_04B_REVERSE_BINDINGS.csv contains 13 verified bindings only. Imported KLUB display reads EP1m constants directly including SIGNAL_TIME 206 outside 144..199; ALSN 0 white,1 red,2 red-yellow,3 yellow,4 green, FB controls additional green indications. Full display data transfer and installed beta resources OPEN. Next batch cab instruments and switches. No C++/XML changes, runtime NOT_RUN, R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2c — PARTIAL

VL60 cab1 XML verified: controller 53, reversor 51, speed 38, CU pressure 40, FL 48, BC 47, BP 49, ER 50. Inventory 21/323 XML read; 302 PATH_ONLY. Reverse index updated. EP1m preferred; physical scales and per-cab semantics must be preserved.

KLUB acceptance requirement agreed with developer: exact equality of EPK state 181 (1 or 2) gives exclusive active display mode; state 3 satisfies neither. This is consistent with intended single active cab, not a confirmed upstream defect. Display power 144/145 separate. Investigate actual computational authority, EPK electrical/pneumatic interlocks and loss of inter-section connection before integration; inactive cab must not spuriously intervene, but never suppress legitimate safety braking. Do not infer actual interlock from display code. No code/resource changes, runtime NOT_RUN. Next cab electrical gauges and brake handles; R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2d — PARTIAL

Verified VL60 cab1 XML: Kluch_367=54, Kran395-ruk=57, Kran_kombin=56, Amp1=44, Amp2=45, kV_engine=43, kV_input=42, selsin=46. Inventory 29/323 XML read, 294 PATH_ONLY; reverse index refreshed. EP1m candidates 23 (key presence, not automatically equivalent to rotation), 24 (key position), 26 (395),25 (combined),18 (engine current, not both VL80S meters),19 (line voltage). Preserve distinct signed currents and raw diagnostic values; EKG selsin VL60 candidate, no EP1m equivalent established. XML ID verification only, keypoint/scale and installed beta validation OPEN. Next cab switches/lamps or automated bulk extraction. No code/resource changes, runtime NOT_RUN, R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2e — bulk scanner added, execution OPEN

Read-only Python standard-library tool tools/rrs-wire-reference/xml_signal_inventory.py scans XML directories, emits inventory.csv and reverse.csv, reports malformed XML, invalid and out-of-range IDs, returns nonzero on errors or empty scan. Example from repository root: python tools/rrs-wire-reference/xml_signal_inventory.py D:/RRS/RRS-source --directory data/animations/vl60 --directory data/sounds/vl60 --capacity 2400 --output audit-vl60 . Capacity 2400 is a proposed audit threshold, not an approved runtime contract. Scanner handles explicit SignalID elements only; specialized references remain OPEN. Tool committed and reread; execution NOT_RUN, local source checkout unavailable in current environment (GitHub DNS failure). Existing 29/323 verified rows unchanged. Next run synthetic tests and full scan on pinned source checkout, reconcile results, inspect installed beta separately. No locomotive code/resource changes, R5/master/WT32 untouched.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2g — отрицательные адреса анимаций

В проверенной ревизии RRS 894087875ce9277236f5fa391154b148a6758da1, viewer/src/ProcAnimation.cpp, anim_step проверяет signal_id >= 0 и границу массива. При отсутствии допустимой привязки server_signal остаётся 0; фиксированные анимации выходят раньше. SignalID=-1 для обычных анимаций классифицировать UNBOUND, не выделять новый адрес. Не распространять автоматически на звуки и специальные модули. По предыдущему локальному разбору архива прочитаны 323/323 XML ВЛ60, 10 резервных привязок -1; сверка архива с закреплённой ревизией и публикация CSV ещё OPEN. На GitHub ранее подтверждены 29 XML. Следующий этап: сверка и публикация реестров, затем звуки. Код и ресурсы не изменены; runtime NOT_RUN. R5 не менять.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b2h — реестр ресурсов ВЛ60

Опубликованы 323 привязки XML из локального архива ресурсов: 29 ранее проверенных по закреплённой ревизии совпали по ID, 284 ARCHIVE_READ, 10 UNBOUND (-1). Обратный реестр: 313 привязок, 229 различных неотрицательных ID. Источник архива не подтверждён полностью по SHA; перенос выполнен по сортированному списку путей, полное побайтовое сравнение с upstream OPEN. Реестры: docs/RRS_STD_04B_RESOURCE_INVENTORY.csv (0f92761), docs/RRS_STD_04B_REVERSE_BINDINGS.csv (03289c2). Это аудит ресурсов ВЛ60, не новая адресация ВЛ80С. Код, ресурсы, R5 не изменены. Следующий этап STD-04b3 — звуковые привязки; runtime NOT_RUN.

<!-- Источник: CURRENT_CONTEXT.md -->
## STD-04b3 — звуковые ресурсы ВЛ60

Закреплённая ревизия RRS 894087875ce9277236f5fa391154b148a6758da1, data/sounds/vl60/sounds.xml: 223 Sound, 222 уникальных ID, 55 Loop=1. ID420 два пространственных источника пескоподачи, сохранять обе записи. Реестр docs/RRS_STD_04B_VL60_SOUND_BINDINGS.csv (e96b7b5). Числовые пересечения с декларациями: {"VL80S_LEGACY":85,"VL80S_OUT":23,"EP1M":218,"VL60":222}; docs/RRS_STD_04B_SOUND_NUMERIC_OVERLAPS.csv (cbbc120). Пересечение не означает семантическое соответствие. Например VL60 247 щелчок подсветки приборов, VL80S 247 звук МВ1. Предлагается отдельная конфигурация звуков ВЛ80С, общие ресурсы ВЛ60 не менять. Сохранять packed sound_state_t и пространственные источники; ЭП1м приоритет. WAV, установленная beta, фактическое воспроизведение и XML ЭП1м ещё OPEN. Следующий этап STD-04b3b — ресурсы ЭП1м и семантическая сверка. Код/ресурсы/R5 не изменены, runtime NOT_RUN.

<!-- Источник: CURRENT_CONTEXT.md -->
## DOC upkeep / STD-04b3b — SOURCE_REVIEWED

Verified base `7ccf58265ebe2ccbf14821ec79c2ff32fe30504b`. The [thematic change history](../../../docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) distinguishes the branch snapshot from unreviewed older individual commits. Updated [sound](../../../docs/LOCOMOTIVE_REFERENCE/13-sound.md), [validation](../../../docs/LOCOMOTIVE_REFERENCE/16-validation.md), [address map](../../../docs/LOCOMOTIVE_REFERENCE/cockpit-address-map.md) and [consumer audit](../../../docs/RRS_STD_04B_CONSUMERS_RU.md). Pinned EP1m XML: 312 emitter records, 311 distinct SignalID, 222 distinct numeric overlaps with the documented VL80S OUT snapshot; XML inventory and CSV comparison only. Legacy 193 no longer emits crane 254 handle shift; OUT 431 remains. Next technical address stage STD-04c: verify effective writers and consumers and draft a collision-free map; installed WAV/live audio and full RRS runtime NOT_RUN. Documentation maintenance: backfill remaining historical sections and review new commits without changing source. No changes to R5/master/WT32.

## Сверка цепочки STD-01–04b3 (22.12.2026)

[Итог по 80 коммитам](../CHANGE_HISTORY.md#поштучная-сверка-исторического-диапазона-m01-i04--std-04b3) подтверждает сохранение OUT 431, исторический характер 974 адресов и отсутствие принятой общей карты. Два больших CSV сверены как целиком добавленные файлы на [b6f76d3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b6f76d3d1f432d2570a41e932a75dad7a2d2ba77) и [9471c2f](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/9471c2f4822b77f54e887df7fc914453142a7584). [Актуальный TCP-контракт](../../Сетевой-протокол-взаимодействия.md) теперь отдельно от R3. Никакого изменения исходников или текущей очереди.
