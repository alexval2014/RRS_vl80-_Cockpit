# Звуки: отключение, фильтр, ресурсы, тесты и заморозка — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [13-sound.md](../13-sound.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-OPT — индивидуальное отключение звуков в XML

Решение разработчика: один основной редактируемый XML звукового банка; каждый Sound можно исключить индивидуально до загрузки ресурсов. Приоритет — отсутствие загрузки WAV, создания буфера и источника для отключённой записи, а не нулевая громкость. Не вводить неподдерживаемый Enabled в штатный XML: сначала проверить pinned SoundManager; совместимый базовый способ — исключение/комментирование целого блока Sound, либо локальный генератор XML при необходимости. Сохранять SignalID и алгоритмы, не менять ядро RRS. Не расширять второстепенные звуки до аудита RAM/CPU. SOUND-08A.9g: завершить черновые привязки с индивидуальным отключением, не активировать неполный банк; проверить загрузчик и затем измерить ресурсы. Runtime memory verification OPEN.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9g.1 — XML opt-out and final six draft bindings

Pinned SoundManager loadSounds does not read Enabled. It iterates Sound nodes, resolves Filename, uses loaded_sounds cache or loads resource. Never deploy authoring XML directly. New docs/sound-drafts/apparatus-extra-sounds.xml contains six IDs 1695–1700, Enabled=0 by default; all six excluded until local generator or upstream support exists. CSV updated, 1679 codec expression corrected. Proposal to upstream: optional Enabled integer 0/1 default 1, skip before resource lookup/allocation. No core edits. Next 9g.2 local offline generator and tests, then resource audit; no further secondary sounds. Full SDK/listening/RAM NOT_RUN. Tail 699.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND — заморозка расширения (решение разработчика)

Не добавлять новые звуковые каналы, алгоритмы и SignalID без отдельного разрешения разработчика. Сохранить существующие реализации и адреса. Разрешены исправления дефектов, завершение XML-привязок, индивидуальное Enabled=0/1 через совместимый генератор, тесты, оптимизация RAM/CPU и акустическая настройка. Следующий этап SOUND-08A.9g.2, затем ресурсный аудит и испытания. Не активировать неполный банк, ядро RRS и R5 не менять. Резерв 1701–2399 не является целью заполнения.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9g.2 — offline XML filter

IMPLEMENTED_TEST_PENDING: tools/generate_sound_xml.py source destination filters Enabled=0, strips Enabled=1, defaults absent to 1, rejects invalid/duplicate flags, atomically writes distinct output. Python 3.9+ standard library. Tests: python tests/test_sound_xml.py. No active bank change, no new IDs, no RRS core changes. Next run tests and resource audit. Do not deploy incomplete draft. Freeze remains active.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-08A.9g.3 — local filter behavior verified

Local Python execution of reproduced generator function passed filter/default/strip, invalid and duplicate flags preserving output, same-path protection, all-disabled output. Exact repository test suite and full SDK build remain pending. Pinned sound-signal.h confirms bool overload createSoundSignal(bool is_play); EKG call valid. No production changes. Next SOUND-OPT-01 resource audit; sound expansion frozen.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-OPT-01a — static buffer reuse audit

Pinned RRS SoundManager caches ASound by dir_path + Filename string. Cache hit uses ASound copy constructor; asound.cpp copies buffer_ IDs and calls alGenSources(1), so same exact path shares OpenAL buffer IDs but has independent source. Six inactive draft XMLs: 64 bindings, 46 distinct filename strings. Counts are potential, not active resources. Two identical sections using same resolved path may share buffers in same manager, but each binding creates source. RAM/CPU measurement and buffer lifetime review pending. No new sounds, no active bank or core edits. Next SOUND-OPT-01b source count and lifetime audit.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-OPT-01b — upstream resource lifetime questions (static)

Pinned RRS 8940878: ASound copy constructor copies buffer_ and wavData_ pointers; destructor calls deleteWAVEDataContainers, alDeleteSources and alDeleteBuffers. SoundManager stores raw ASound pointers and its destructor only destroys context and closes device. Questions for author: ownership of shared buffers, release of ASound/log objects and behavior on repeated vehicle loading; not confirmed runtime leaks. MaxSources default 65535, clamped 1..1000000, passed as ALC_MONO_SOURCES request, not measured capacity. Context attribute list has two elements with no explicit terminating zero: ask author to verify API contract. Do not edit core. Runtime tests pending. Next SOUND-OPT-01c offline bank inventory and measurement procedure; no new channels.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-OPT-01c — offline WAV inventory

IMPLEMENTED_TEST_PENDING: tools/audit_sound_bank.py config.xml bank_directory prints JSON inventory, enabled/disabled counts, exact filename reuse, PCM size estimate, SHA256 identical file groups, missing/unreadable files. Read-only; standard Python wave supports PCM formats supported by installed Python, not all RRS WAV variants. Incomplete inventory returns exit 1. Tests tests/test_audit_sound_bank.py written, not executed. No new IDs, no active bank changes. Next run exact tests and prepare runtime measurement procedure.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-OPT-01d — automated tests and measurement protocol

Baseline workflow now explicitly runs both sound Python test scripts and triggers on their tool changes. CI result PENDING, do not claim PASS until checked. Windows measurement protocol docs/SOUND_RESOURCE_TEST_RU.md. No active bank, production code, SignalID or RRS core changes. Next verify CI and proceed to bank assembly/acceptance.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## SOUND-OPT-01e — standalone regression verified

GitHub Actions 50888575279 on 006d7f3: completed success; explicit sound XML and WAV inventory test step success, standalone CMake build, five registered tests and additional brake/RT tests success. Sound feature expansion frozen; software utility work VERIFIED in standalone CI. Full RRS SDK build, working WAV bank, runtime RAM/CPU and acoustic acceptance OPEN. Do not equate standalone regression with full locomotive acceptance. Return to main locomotive work; pending sound bank and runtime acceptance tracked separately. No production changes.
