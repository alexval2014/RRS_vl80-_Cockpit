# Дерево готовности ВЛ80С — RRS 1.10.0

> PRE-01-FIX01: [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129) — configure и compile PASS на `29d9c0b087e23728b67ff4f31d83354a255c71d4`, Linux, закреплённый RRS v1.10.0-devel, КЛУБ OFF. Предыдущий FAIL 50904892153 устранён заменой enum выпуска клапанов и подключением заголовка СМЕ. Windows SDK, КЛУБ ON и запуск в симуляторе не проверены в этом прогоне; формальная приёмка не повышена.

## Активный маршрут предрелиза (2026-12-22)

[PRE-01–06 и приоритеты P0/P1/P2/P3](RRS110_PRERELEASE_RU.md). PRE-01 — Linux compile PASS [CI 50905761129](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50905761129), PRE-02 live NOT_RUN; M01-I07.16 standalone regression и legacy inventory SUCCESS на 8529ae0 (50889463101, 50889462912). Второстепенная детализация отложена без изменения фактических статусов. Формальная приёмка 9/63, не процент реализации.

Обновлено: 2026-12-22. Рабочая ветка `RRS_vl80_Cockpit`.

## Четыре независимых показателя готовности

| Показатель | Текущая измеримая база | Правило подсчёта |
|---|---|---|
| Реализация | 80 зарегистрированных входов (60 CAB1 + 20 COMMON); полный знаменатель функций не установлен | Реализованные функции / утверждённый реестр функций |
| Тестирование | 4/7 пакетов 02.3 с изолированным CI; полный охват функций не установлен | Функции с подтверждённым автоматическим тестом / тот же реестр |
| Документация | Количественный аудит ещё не проведён | Функции с актуальным описанием интерфейса, поведения и ограничений / тот же реестр |
| Окончательная приёмка | 9/63 (14,3%) формальных этапов | Принятые этапы / 63; частичная сборка не заменяет запуск |

До формирования полного реестра функций проценты первых трёх показателей не вычислять. Регистрация входа не равна полной реализации функции. Частичный тест не считать полным покрытием. При изменении реестра фиксировать изменение знаменателя. Четыре показателя независимы, не усреднять.

## Детализация текущего рабочего пакета

| Измеримый результат | Текущее состояние |
|---|---|
| Нативные входы CAB1 | 60 зарегистрировано |
| Нативные входы COMMON | 20 зарегистрировано |
| Пакеты реализации 02.3 | 4/7 с изолированным CI; 3/7 частично |
| Текущий пакет I07 | I07.16 — порядок N414, standalone CI SUCCESS; PRE-01 — Linux compile PASS, остальные конфигурации OPEN |
| Изолированные проверки оборудования | 39 475 PASS на 855224e |
| Базовая регрессия | 6/6 CTest на ранее проверенной контрольной точке |
| Текущий звуковой пакет | SOUND-OPT-01e standalone CI SUCCESS; расширение заморожено |
| Сборка / живой запуск | Linux, КЛУБ OFF — PASS; Windows, КЛУБ ON и живой запуск — NOT_RUN в PRE-01 |

Формальная приёмка плана: 9/63. Это отдельный контрольный показатель, **не процент реализации**.

Счётчик отражает объём реализованных интерфейсов и завершение технических пакетов, а не число коммитов. Не суммировать разнородные показатели в искусственный процент. При расширении перечня пакетов явно менять знаменатель; при каждом обновлении указывать новый результат, область проверки и оставшиеся ограничения.

🟢 ✅ завершено в указанном объёме · 🟡 🚧 в работе / частично · 🔴 ❌ не принято / не начато · ⚪ ⏸ отложено.

[План](RRS110_VL80S_MIGRATION_PLAN_RU.md) · [Журнал доказательств](RRS110_PROGRESS.md) · [Вопросы автору](RRS_UPSTREAM_ISSUES.md)

- 🔴 **RRS110-10 — Документация и релиз (0/4)**
  - 🔴 ❌ **10.1** — Обновить docs/LOCOMOTIVE_REFERENCE/12-tcp.md, cockpit-address-map.md, 11-cockpit.md, таблицы/HTML, README тестов, wire-reference.
  - 🔴 ❌ **10.2** — Создать release report: базовые и финальные SHA, SDK/toolchain, сборки, install manifest, результаты всех gate, логи, известные ограничения, изменения относительно исходного кода.
  - 🔴 ❌ **10.3** — Согласовать принятие пользователем после запуска RRS и проверки модели.
  - 🔴 ❌ **10.4** — Сформировать отдельное ТЗ для будущего универсального клиента C#/C++/ESP32: общая транспортная библиотека, профили локомотивов, mapping физического пульта, diagnostics/state machine.
- 🟡 **RRS110-00 — База, SDK и тесты (2/4)**
  - 🟢 ✅ **00.1** — Проверить HEAD, доступность SHA RRS/ЭП1М, правила проекта, состояние текущих CI, наличие чужих изменений.
  - 🔴 ❌ BLOCKED **00.2** — SDK и ABI
  - 🟢 ✅ **00.3** — Запустить имеющиеся автономные тесты без изменения продукта: tests/run_checks.py, Python unittest, CMake/CTest при наличии.
  - 🟡 🚧 **00.4** — Контрольная сборка
- 🟢 **RRS110-01 — Реестр API (5/5)**
  - 🟢 ✅ **01.1** — Сравнить только Vehicle и container: vl80s/include/vl80s.h, vl80s/src/vl80s.cpp, vl80s-step-controls.cpp.
  - 🟢 ✅ **01.2** — IOController, ControlHandler, XML loader, клавиатура/мышь, анимации, сигнал/слот, lifecycle, GET_MODULE, include/export.
  - 🟢 ✅ **01.3** — Сверить Device/Vehicle/Joint, конфигурацию фабрик и устройства: сцепки, концевые краны/рукава, пневматические магистрали и тормоза, колёсные пары.
  - 🟢 ✅ **01.4** — Сверить электрические, тяговые и тормозные аппараты, таймеры, power units, ALSN/EPK, speed map, КЛУБ, звук, topology/profile.
  - 🟢 ✅ **01.5** — Сравнить top-level CMakeLists, все модульные CMake, зависимости Qt и SDK, include/link/export/install paths, ресурсы и упаковку.
- 🟡 **RRS110-02 — Vehicle и нативные входы (2/4)**
  - 🟢 ✅ **02.1** — В vl80s-step-controls.cpp заменить прямой доступ к control_inputs централизованно в controlValue/controlBool на vc_inputs.contains/getValue/size.
  - 🟢 ✅ **02.2** — Перенести initNativeControlInputs: schema=615, ожидаемые CabinesNum+1, все 60 актуальных ID CAB1, эквивалентный порядок инициализации фактическими устройствами.
  - 🟡 🚧 **02.3** — Миграция legacy-управления
    - 🟢 ✅ M01-I01 — контракты входов (CI)
    - 🟡 🚧 M01-I02 — ПКЕ-251: изолированный тест PASS, N178/E57/E36 подтверждены, автоматический аудит потребителей CI_PENDING
    - 🟢 ✅ M01-I03 — краны и рычаги (изолированный CI)
      - ⚪ ⏸ 166/167 — уточнение фиксации у автора RRS-UP-001
    - 🟢 ✅ M01-I04 — команды рукавов (изолированный CI)
    - 🟡 🚧 M01-I05 — геометрия ВЛ60 временная, статический CI PASS
    - 🟢 ✅ M01-I06 — СМЕ (166 проверок, CI PASS)
    - 🟡 🚧 M01-I07 — ревизия
      - 🟢 ✅ I07.1–I07.6 — инвентаризация и проверка семи обработчиков
      - 🟡 🚧 I07.7 — КМ-84: SOURCE_REVIEWED, эквивалентность OPEN
      - 🟡 🚧 I07.8 — Switcher/Axis изучены, Ctrl+S CI PASS
      - 🟡 🚧 I07.9 — Ctrl+E CI PASS
      - 🟢 ✅ I07.10 — тесты конфигурации, CI PASS
      - 🟡 🚧 I07.11 — блокировки SOURCE_REVIEWED, поведение OPEN
      - 🟡 🚧 I07.12 — обнаружен конфликт порядка КМ-84/СМЕ, runtime OPEN
      - 🟡 🚧 I07.13 — статический тест порядка, CI PASS
      - 🟡 🚧 I07.14–I07.15 — ранний запрет КМ-84, 60 проверок CI PASS
      - 🔴 ❌ Полная компиляция и живой ввод
  - 🔴 ❌ **02.4** — Порядок инициализации
- 🔴 **RRS110-03 — Viewer IOController (0/4)**
  - 🔴 ❌ **03.1** — Адаптировать vl80-iocontroller/include,src,CMakeLists под сигнатуры IOController/ControlHandler целевого SDK, Qt moc, экспорт, factory.
  - 🔴 ❌ **03.2** — Сверить XML обоих профилей (cfg/vehicles/vl80s/*iocontroller.xml, vehicle XML, schema 615, IOControllerModule/Config, CustomModulesDir).
  - 🔴 ❌ **03.3** — Проверить штатные обработчики Toggle, Button, Switcher, Axis, пружинный возврат, повтор клавиш, начальную установку, приоритет.
  - 🔴 ❌ **03.4** — Разделить requested, accepted, observed state.
- 🔴 **RRS110-04 — Оборудование локомотива (0/11)**
  - 🔴 ❌ **04.1** — vl80-equipment/CMakeLists и базовые классы Device, electric-module, mode-switch, legacy-key-device, Timer/solver/interfaces, конструкторы и владение.
  - 🔴 ❌ **04.2** — vl80s-init/step-couplings.cpp, пневмоснабжение и магистрали, сцепки/рукава/концевые краны, давление и единицы.
  - 🔴 ❌ **04.3** — vl80s-init/step-brakes-control.cpp, brakes-equipment, brake interaction, УБТ, КРМ395, КВТ254, VR483, тормозные механизмы.
  - 🔴 ❌ **04.4** — Силовое управление, щитки 210/215/216/223–229, панели, питание, контакторы и реле.
  - 🔴 ❌ **04.5** — Пантограф, ГВ, трансформатор, ЭКГ, ВУ, ТЭД, тяга, vl80s-init/step-power-circuit.cpp, traction.
  - 🔴 ❌ **04.6** — Вспомогательные машины: ФР, МВ, МК, маслонасос, охлаждение, компрессор, тепло/защита.
  - 🔴 ❌ **04.7** — РТ: БУРТ125/ВУВ60, резисторы, 49/50, 46/47, ЛК, замещение; существующие rt_shadow/preparation/latch.
  - 🔴 ❌ **04.8** — СМЕ: joint-vl80-sme, vl80-sme-connector/signals/transport, vl80s-init/step-sme.cpp, aux/brake/traction-SME.
  - 🔴 ❌ **04.9** — Классическая безопасность: АЛСН, ЭПК, РБ/РБП/РБС, 3СЛ-2М, vl80s-init/step-safety-devices.cpp, safety-equipment.
  - 🔴 ❌ **04.10** — Опциональный vl80-klub/third_party/ep1m-klub: сборка, профиль, SpeedMap, signals, дисплей, звуки; КЛУБ shadow без полномочий.
  - 🔴 ❌ **04.11** — vl80s-signals.cpp, vl80s-output.cpp, все *-output.cpp, debug, sounds.
- 🔴 **RRS110-05 — Полная сборка и упаковка (0/4)**
  - 🔴 ❌ **05.1** — Настроить CMake target graph, зависимости Qt/SDK, includes, exports, module install, platform path, RPATH/runtime DLL/SO.
  - 🔴 ❌ **05.2** — Проверить install manifest: cfg/trains, cfg/vehicles, modules, data/animations/models/sounds, resource paths, layout/наименование фабрики; активный и неактивный профиль.
  - 🔴 ❌ **05.3** — Чистая полная Release-сборка под целевой RRS, Qt и поддержанный компилятор.
  - 🔴 ❌ **05.4** — Установить в отдельную тестовую копию RRS; проверить загрузку addon/IOController/Joint без старых DLL, старт одной секции и штатного двухсекционного состава, без внешних команд.
- 🔴 **RRS110-06 — Wire-контракт (0/4)**
  - 🔴 ❌ **06.1** — Извлечь StructureType enum с учётом комментариев/явных значений, QDataStream producer/consumer, qt default precision, версии потока, endian, типы параметров.
  - 🔴 ❌ **06.2** — Вычислить независимо бинарные эталонные пакеты TYPE 30 N=0/1, 39, 40 обоих флагов, 41, 42; float32→binary64, negative zero, неверные длины/тип/приоритет.
  - 🔴 ❌ **06.3** — Реальный Qt6 тест producer/consumer с версиями Qt целевого SDK; подтвердить каждый вектор, размер float, сигналы, TYPE39 id int32, params, roundtrip.
  - 🔴 ❌ **06.4** — Зафиксировать compression flag и LZ4 оболочку, формат поля original_size, лимиты, отличие от Qt qCompress, типы ошибочных пакетов, TCP-framing, ответ неизвестной/неправильной ПЕ, приоритеты и init behavior.
- 🔴 **RRS110-07 — Кодек и TCP-клиент (0/7)**
  - 🔴 ❌ **07.1** — В tools/rrs-wire-reference создать явно версионированный профиль 1.10.0; R3 оставить как исторический, старый формат не позволять случайно использовать с новой целью.
  - 🔴 ❌ **07.2** — Реализовать потоковое выделение кадров из TCP: partial reads, concatenated, bounds, zero/huge lengths, timeout, disconnect, stale.
  - 🔴 ❌ **07.3** — LZ4: сначала несжатый профиль с явным GET=1 для pinned SHA; зафиксировать отказ на неожиданном сжатии.
  - 🔴 ❌ **07.4** — Обновить tools/rrs-vl80-tcp-probe/main.cpp: value + quint32(0) + priority, явный параметр GET flag, использовать штатный TcpClient целевого SDK; feedback.h validate count/vehicle/finite.
  - 🔴 ❌ **07.5** — Добавить обработку TYPE39 через официальный сигнал TcpClient, verify payload/entity/cab/id/value.
  - 🔴 ❌ **07.6** — Состояния клиента CONNECTING → SYNC/READ_ONLY → READY → STALE/DISCONNECTED.
  - 🔴 ❌ **07.7** — Владение: per-control HARDWARE 30, проверка touched controls, безопасное завершение/отказ в reset всей ПЕ при конкурирующем владельце.
- 🔴 **RRS110-08 — Живой сервер RRS (0/5)**
  - 🔴 ❌ **08.1** — Запустить точный RRS/VL80С в изолированном тестовом сеансе, выбрать vehicle_idx по F9/штатным сведениям, CAB1=0.
  - 🔴 ❌ **08.2** — Проверить запрос 40 с флагами 0/1, фактическое сжатие/несжатие (может зависеть от данных), фрагментацию, RTT, нагрузку 10 Гц.
  - 🔴 ❌ **08.3** — После read-only PASS отправить одну обратимую команду неопасного в симуляторе органа (например освещение), фиксировать до/после, TYPE30 и фактический output.
  - 🔴 ❌ **08.4** — Проверить приоритеты с Viewer: HARDWARE только тронутый орган; FULL для остальных; штатное освобождение по согласованной политике.
  - 🔴 ❌ **08.5** — Два подключения, контролируемый disconnect/reconnect, restart RRS, timeout, смена ПЕ.
- 🔴 **RRS110-09 — Функциональная приёмка (0/11)**
  - 🔴 ❌ **09.1** — Все 57 входов по CSV — активный/неактивный профили: toggles, buttons, axes, switchers, edge/release и границы.
  - 🔴 ❌ **09.2** — КМ84: вставка/изъятие реверсивки, позиции 0..5/0..7, тормозной вал; механические блокировки, переходы и отказ команды.
  - 🔴 ❌ **09.3** — 395 — 7 позиций, 254 — диапазон и отпуск, УБТ/комбинированный, исходные давления ГР/ТМ/УР/ТЦ.
  - 🔴 ❌ **09.4** — ЭПК, АЛСН, РБ/РБП/РБС, сигналы и защита, штатное аварийное действие.
  - 🔴 ❌ **09.5** — Токоприёмники, ГВ, возврат защиты, щитки, ФР/МВ/МК/маслонасос и контакторы.
  - 🔴 ❌ **09.6** — ЭКГ, тяговой тракт, набор/сброс, останов, обесточивание, РТ и БЗТС 187 с проверкой 733/734/737.
  - 🔴 ❌ **09.7** — СМЕ: 2 секции, старт/смена ведущей, направление, одна кабина на ПЕ, допустимые составы из нескольких секций (если штатно поддержаны), отсоединённая секция.
  - 🔴 ❌ **09.8** — Сигналы: проверить размер 1400, все реально используемые ControlID→SignalID; автоматический audit writers, шкалы legacy и физические OUT, конечность, единицы/диапазоны, динамика.
  - 🔴 ❌ **09.9** — Viewer: анимации, hotkeys, mouse, приборы, лампы, звук; проверка начального и изменённого положения, active/inactive XML и смена секции.
  - 🔴 ❌ **09.10** — KLUB OFF/ON: запуск в обоих режимах; опциональный дисплей, init/power/profile/ALSN/бдительность, диагностический shadow, отсутствие влияния на classic.
  - 🔴 ❌ **09.11** — Длительный smoke/restart с TCP 10Hz, сменой состояний, контроль памяти/потоков и отсутствия постоянного рассогласования.

## Правила обновления

После каждого этапа обновлять дерево вместе с журналом и NEXT_TASK.md. Зелёный статус относится только к доказанному объёму. Не закрывать родительский этап при открытом обязательном критерии. Параллельные STD/KLUB/RT задачи не считать завершёнными по этому дереву.

## I02 — inventory verified / inherited shield225 defect corrected
26dd20f inventory run 50812857240 and baseline 50812857071 SUCCESS. Sound publication in vl80s-sounds.cpp lines 23/24/81 references horn and sand_system (201/202/241); actual actuator command path still OPEN. Shield225 lines 51–55 drive N178 and E57 from TUMBLER_SVISTOK in both current branch and archive/vl80s-r3-r5. Corrected E57 to TUMBLER_TIFON in c937c23, static regression added, CI_PENDING. This is an inherited VL80S source defect, not an upstream RRS API defect. No changes to R5. Next verify CI, locate actual horn/sand actuator declarations and step path, compare EP1M. Full runtime NOT_RUN.

## I02 — inherited shield225 fix CI VERIFIED; actuator integration gap
EA76808 baseline 50813661917 and control access 50813661977 SUCCESS. Direct read vl80s-sounds.cpp confirms 201/202/241 assignments are block-commented; inventory is lexical and includes comments. vl80s.h lacks horn/sand_system declarations. EP1M devel-for-1.10.0 ep1m.h:324/327 declares TrainHorn per cab and shared SandingSystem; step-controls.cpp:189–194 ORs driver/assistant commands separately, 259–261 ORs sand buttons; step-pneumo-supply.cpp:29–30 includes their FL flow. VL80S is section-based; do not copy two-cab topology or bypass N014. Class initialization/config, pressure/flow and adhesion interface must be verified before implementing. No runtime claim. Next locate EP1M init/step actuator code and pinned core APIs; treat missing physical subsystem as separate implementation package, not merely migration of existing input.

## I02 — TrainHorn integration IMPLEMENTED / CI_PENDING
Per-section TrainHorn (parent this), default train-horn config, lockManualControl(true) as EP1M. Independent N178/E57 from shields225/228 ORed, FL pressure and flow integrated in stepPneumoSupply, sound IDs 201/202 uncommented. SHA 4c522ed. No audio files supplied yet; user will source VL80T ZDS_New recordings. SandingSystem remains pending: pinned core sanding-system.cpp stepKeysControl unconditionally overwrites is_sand from keyboard, Device::step calls it before ODE; EP1M uses external setSandDeliveryOn but no lock in this API. Need verify and use explicit native adapter or upstream fix, not silently bypass physics. 241 remains commented. Full build/live NOT_RUN. Next verify CI and audio resource layout, integrate sand safely.

## I02 — EP1M sanding port, IMPLEMENTED / CI_PENDING
149ec51: per-section SandingSystem, default config, provisional full bunker, E36 shield228/229 OR, FL pressure/flow, sound 241 restored. Thin subclass overrides only stepKeysControl to prevent pinned RRS keyboard overwrite; physical ODE unchanged. EP1M friction and payload integration not yet ported pending verification of VL80S psi lifecycle and payload configuration; no claim of adhesion support. Full build/live/audio NOT_RUN. Audio assets to be supplied later from ZDS_New. Next verify CI, add routing regression, integrate friction and mass safely.

## SOUND — отдельная программа, не принятый этап миграции

[Дорожная карта](RRS110_SOUND_DEVELOPMENT_PLAN_RU.md). 🟡 SOUND-01A/STD-04c NEXT (частичная исходная оценка), 🔴 SOUND-01B–10 OPEN. Реализация/тестирование/документация по полному реестру звуков — знаменатель пока неизвестен; не менять общие показатели 9/63 или статус родительских этапов 04.11/05.2/09.9. Профили сейчас SoundDir=vl60, локальный XML пуст; собственный пакет не подключён. I02 baseline и inventory на 149ec51 SUCCESS, полная сборка/живое воспроизведение NOT_RUN.


## SOUND-01A.1 — legacy sound inventory (2026-12-21)

[Реестр](RRS110_SOUND_LEGACY_REGISTER.csv), commit 0957dec50e6e23fda4822dcbf9064ae45ab29847: 92 declared sound IDs, 46 active writers, 4 forced zero, 42 without active writer; no duplicate IDs in this enum. Lexical extraction excludes comments. VL60 binding CSV: active 297–299 unbound; 201/202/203/205/221 semantic mismatches. Binding semantics and live audio not verified. Native SoundManager unchanged; prioritize existing EP1M algorithms, STANDARD TED first; extended smoothing/crossfade deferred to separate optional task. Next SOUND-01A.2 inventory future apparatus and allocate collision-free IDs after capacity audit. No production changes, no new formal acceptance.


## SOUND-01A.2 — preliminary apparatus register

Candidate CSV: docs/RRS110_SOUND_CANDIDATES.csv (547f8451fcda68ebaeb85e440114627927fb275b). 119 rows: 42 control-state candidates, 6 native contactors, 1 K135 relay, 30 other state candidates, 34 EKG contacts deferred to avoid duplicate audio, 6 handle/key events. These are candidates, not 119 verified independent functions; shield215/216/228/229 and non-OUT devices still require audit. Current declared vector capacity 1400, 974 distinct numeric IDs in two headers including count constants, 426 numerical holes within vector (count constant excluded from hole calculation); 301–399 explicitly reserved, 1380–1399 numerically vacant. Holes are not approved allocations. No new sound IDs assigned, no vector expansion. Next SOUND-01A.3: verify actual XML consumers and native handle/contactors APIs, propose small first allocation within existing capacity. Native engine only; no code or runtime tests in this package. Formal acceptance 9/63 unchanged.


## SOUND-02A — native handle/key publication

Implementation dd670f2008d368be59a996a708f9d20a228d7fb9: IDs 1382/1383 PneumoBrakeLock LOCK_HANDLE_INSERTED/REMOVED; 1384/1385 AutoTrainStop KEY_INSERTED/REMOVED. Existing vector capacity unchanged. Five source/header/controller XML files checked for numeric collisions before allocation; complete consumer audit remains open. EP1M donor API confirmed, full compile/runtime and WAV bindings NOT_RUN. Four new publishers implemented, 50 active by previous lexical inventory plus four; formal acceptance 9/63. Next: verify CI, add native contactor sounds and KM84 handle events. No core changes.


## SOUND-04A — contactor and relay publication

Implementation d07aa8c364a8991771f050c85c1ef68ba1865a93: 1386–1389 LK51–54, 1390–1391 excitation contactors, 1392 K135. Native CHANGE_SOUND, null-safe publication, existing capacity unchanged. Five source/header/XML files checked for numeric collisions; full consumer audit, compile, CI and WAV binding remain open. 57 active publishers by previous inventory +11. Formal acceptance 9/63. Next verify native API/build and add KM84 handle events. No core or physics changes.


## SOUND-02B — KM84 handle audio

Implementation 025b5189634ef04a7f91bb979b22c48c3015195d. IDs 1380/1381 use existing is_revers_handle Trigger ON_SOUND/OFF_SOUND through ControllerKM84 getSoundState/getSoundSignal; original insertReversHandle and interlocks unchanged. NUM_SOUNDS 3->5, old indices preserved. 59 active publishers (46+13). Native Trigger startup/repeat behavior, full compile, CI and WAV bindings NOT_RUN. Next consolidate sound ID register and test native events before further expansion. Formal acceptance 9/63. Core and physics unchanged.


## SOUND-03A — existing shield audio discovery

Shield_223::stepSoundsSignals and Shield_224::stepSoundsSignals already publish 34 real Trigger ON/OFF channels for 17 controls, plus two forced-zero radio channels. ElectricModule::step invokes the publisher when analogSignal is non-null; actual pointer initialization/live execution still to verify. Prior 59 count covered central publisher only; 93 real source assignments across these three files, not a full project count. Preserve legacy numeric IDs; shield224 legacy FAN6/FAN5/FAN4/FAN3/FAN2/FAN1/COMPRESSOR/PHASESPLITTER actually map SIGNAL_LIGHTS/FAN4/FAN3/FAN2/FAN1/COMPRESSORS/PHASE_SPLITTER/AUX_MASHINES. No new code in this audit. First package control CI 50833582010 SUCCESS; baseline 50833581868 last observed in_progress. Next verify pointer initialization and add missing shield225–229 audio, after capacity audit. Formal 9/63.


## SOUND-03B — shield sound accessors

Implementation through a1dec7863aba842cc27f6539932f52a4ba07a0da: Shield_225/226/227/228/229 expose getTumblerSoundSignal(idx,event), bounds and ON/OFF checks, native Trigger state. 15+3+7+3+1=29 controls, 58 potential events. No global IDs allocated or publishers added; 93 previously discovered source assignments unchanged. Compile and runtime NOT_RUN. Next audit signal capacity and allocate bindings; do not expand array without approval. Formal acceptance 9/63.


## SOUND-03C — approved capacity extension

User approved 2400 signals. Implementation 9bdec9371c6fd30c2069ab6670ec71a155a372d9; test 37a01748f02fe5c82c4b04f8ac9705e683877883. Capacity 1400->2400, 987 previous numeric declarations below 1400 compared against pre-change headers, zero changes. 58 unique new IDs 1400–1457, one writer each; 942 tail reserve. Shield225 1400–1429, 226 1430–1435, 227 1436–1449, 228 1450–1455, 229 1456–1457. 151 discovered real source assignments across central and shield publishers, not full inventory. Static SDK compatibility partial per STD-04a/b; beta build, network capture, external clients, WAV and CI pending. No RRS core changes. Formal 9/63. Next CI and capacity regression, then shields215/216.


## SOUND-03D — breaker audio and regression repair

Baseline 50835557224 FAILED compiling shield228 test double missing Trigger sound API; control 50835557100 SUCCESS. Stub interface fixed 46a0578a39b61268e6edbbdbfd8e96958e4823e4 (no actual sound encoding tested). Implementation 05a93a0226560c669b99268720bb47eb040d57f8 adds native Trigger accessors and 38 publishers: shield215 VA1–14 IDs1458–1485; shield216 VA32–36 IDs1486–1495. No breaker logic change. 189 discovered source assignments, reserve1496–2399. New CI/full compile/live pending. Formal 9/63. Next verify CI and breaker address contracts.


## SOUND-04B — apparatus state audio mirrors

Baseline 50836062598 and inventory 50836062724 SUCCESS for 05a93a0. New implementation 721051f3a650b4f5c727d1980798d2c6066868aa adds eight audio-only Trigger mirrors: 1496–1499 contactors31–34, 1500/1501 brake switch brake/traction position predicates, 1502/1503 TRT153/155 trip state. First observation uses native setInitState, missing device resets initialization; no physical state writes. Brake switch predicates may emit departure and arrival events; verify desired acoustic behavior, not independent 49/50 physical states. Sampling can miss intermediate transitions. 197 discovered source assignments, reserve1504–2399. New CI/full compile/audio NOT_RUN. Next static and native Trigger regression, remaining relay inventory. Formal 9/63.


## SOUND-04C — protection relay audio

Previous baseline 50836367510 and inventory 50836367623 SUCCESS. Implementation 0b6a9a082d0747d4ed5aa34485e309245aa41818: eight additional audio-only Trigger mirrors for actual latched protection flags RMT, RP1–4, BRD61/62, RZ88, IDs1504–1511. Trip/reset transitions, silent initial observation. These are protection model states, not independently modeled coil motion. EKG204/AUX113 and remaining relay candidates deferred pending semantics. 205 discovered source assignments; reserve1512–2399. New CI/full compile/WAV NOT_RUN. Formal 9/63. Next verify native mirror contracts and remaining apparatus or SOUND-05.


## SOUND-05A — auxiliary machines

Previous baseline 50836710793 and inventory 50836710154 SUCCESS. EP1M uses MotorFan LOW_FREQ/HIGH_FREQ, VL80S uses ACMotorFan single sound channel; pinned ACMotorFan ignores idx, supports RegulateSoundByOnOff/Pitch. Do not copy dual-speed channels blindly. Existing VL80OilPump getSoundSignal published at1512 in ddc71c86db84bb148477bfa226313d90ae06b8fd, no physics change. 206 discovered source assignments, reserve1513–2399. New CI/full compile/WAV pending. Next audit actual fan config and auxiliary compressor, oil pump pitch range and resource binding. Formal 9/63.


## SOUND-05B — fan sound configuration audit

Previous baseline 50837044872 and inventory 50837045492 SUCCESS. Existing motor-fan-vl80s.xml and initAuxMachines already set RegulateSoundByOnOff=false and RegulateSoundByPitch=true. Pinned ACMotorFan sound state threshold 0.5*omega0, pitch omega/omega0. No physics or fan config change needed. Static regression test c7c66e171643604d68538fd94ad66a32d3d2f83d added for four fan publishers and oil pump. Auxiliary compressor KB-1V/P11M is physically modeled and stepped; exact native Compressor sound API not located at attempted pinned path, nominal sound reference speed not established, deferred rather than inventing. 206 sources unchanged, formal9/63. Next SOUND-06A or resolve auxiliary compressor SDK source. New test CI pending.


## SOUND-06A — штатные скоростные диапазоны ТЭД

Предыдущий CI: baseline 50837570733, control 50837570774 SUCCESS. Перенесены 68 публикаций ЭП1м (донор 471ff31e), ID1513–1580, условие любого из четырех traction_motor с abs(getAncorCurrent()) >=100 A, скорость abs(velocity)*Physics::kmh. Первый диапазон (0.5;6], далее шаг 2 км/ч до138, последний >138. Сохранены формулы первого диапазона до акустической калибровки. Код 309e6e6, совместимость getter 438981b, статический тест c88d039. 274 обнаруженных публикации, резерв1581–2399. Новые WAV, полная сборка, воспроизведение, проверка РТ и новый CI пока не подтверждены. CROSSFADE отложен. Формальная приемка 9/63. Далее проверка CI и SOUND-07.


## SOUND-07A — пневматические аппараты

CI предыдущего SOUND-06A: baseline 50838521134, control 50838521224 SUCCESS. По штатным интерфейсам RRS (8940878) добавлено 48 публикаций: семь концевых кранов (открытие, закрытие, выпуск из рукава), семь рукавов (соединение, разъединение, выпуск из магистрали), два вентиля ВЗ104/КЭП6 (открытие, закрытие, выпуск). ID1581–1628, код 6d4ebe49d409a4cb54d93c027dd0a2cfa05f5550. CHANGE_SOUND не дублируется с OPEN/CLOSE. 322 обнаруженные публикации, резерв1629–2399. Новый CI, полная сборка, WAV и акустика не проверены. Далее SOUND-07B: РТ и остальные приборы, статический тест пневматики. Формальная приемка 9/63.


## SOUND-07B — разобщительные краны

Предыдущий CI baseline 50839862961, inventory 50839863026 SUCCESS. Добавлены девять штатных публикаций PneumoShutoffValve для shutoff_pant, shutoff_ad_bp, shutoff_ad_il, ID1629–1637, код b5eaf871250525547e067cfc2ff0bbc4f8ff3f34. Статический тест всех 57 новых пневматических каналов 8f2720adcaae2d1a1c4cf8d8300ff949f078ab18. 331 обнаруженная публикация, резерв1638–2399. Воздухораспределитель: точный SDK заголовок пока не найден; РТ: отдельный алгоритм не добавлен, существующие контакторы и вентиляторы уже озвучены, требуется аудит генераторного тока. Новый CI и полная сборка не подтверждены. Далее SOUND-07C, РТ. Формальная приемка 9/63.


## SOUND-07B — разобщительные краны и проверка РТ

Предыдущий CI 50839862961/50839863026 SUCCESS. В рабочей ветке обнаружены уже добавленные девять штатных публикаций PneumoShutoffValve 1629–1637; повторно не записывались. Добавлен статический тест всех 57 пневматических каналов 19830452619977f713f71eb2d2c967d18d3131ba. В stepRheostaticBrake фактический ток якоря traction_motor используется для brake_resistor[i]->setCurrent(std::abs(...)); существующий SOUND-06A уже использует абсолютный ток этих же двигателей, поэтому отдельный дублирующий канал ТЭД не нужен. Акустическое отличие РТ, охлаждение резисторов и воздухораспределитель остаются OPEN. 331 обнаруженная публикация, резерв1638–2399. Новый CI и полная сборка не подтверждены. Формальная приемка9/63.


## SOUND-07C — защиты реостатного тормоза (2026-12-21)

База `cbce7ee8b8de9518f7b925ff5dd68925a5179fd1`. SOUND-07B: тестовый коммит 19830452619977f713f71eb2d2c967d18d3131ba, [baseline 50841561480](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561480) и [control access 50841561541](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50841561541) SUCCESS.

Добавлены шесть локальных звуковых зеркал фактических защёлок защиты РТ: РПТ1–4 (1638–1641), РТВ1 (1642), РТВ2 (1643), без записи в физику, команды и СМЕ. Это события изменения модельных флагов, а не отдельно испытанная механика реле. Суммарный rt_protection_trip и удалённая защита не озвучиваются повторно. 337 обнаруженных публикаций, резерв 1644–2399 (756 адресов); 2400 сигналов, 60 CAB1 + 20 COMMON и прежние ID сохранены. Общий helper `vl80-apparatus-sound.h` сбрасывает звуковой Trigger при повторной доступности: upstream setInitState не сбрасывает старый счетчик. Штатный SoundManager и физика не изменены.

Точный API ВР483 найден в RRS 8940878: simulator/device/include/airdistributor.h и simulator/vr483/{include/vr483.h,src/vr483.cpp}; специализированного звукового интерфейса нет. QBC = Q_kdr_bc + Q_sr_bc_fast + Q_sr_bc_slow − Q_bc_atm; нет публичного независимого расхода атмосферного выпуска. Не имитировать весь выпуск из QBC или QBP без отдельной проверки. БТР171 не имеет звукового API, отдельный звук резистора/охлаждения требует подтверждения реального источника. МК основной уже использует ACMotorCompressor::getSoundSignal, локальный вспомогательный Compressor KB-1V не имеет собственного звукового API. ТЭД, ЛК/46–47 и вентиляторы не дублировать.

Тесты: статический контракт ID/слотов; изолированный C++17 тест реального upstream Trigger на 22 зеркалах (инициализация, удержание, переходы, циклический счётчик, исчезновение и возврат, независимость) в control-access workflow. CI для [50c51ee](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/50c51ee46e09502ae5a4e9b78d818846f38fb4e0): [baseline 50843605679](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605679), [inventory 50843605622](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605622), [SME 50843605670](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605670), [control access 50843605664](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50843605664) — SUCCESS. Job 156921925986: реальный upstream Trigger, 22 зеркала, startup/hold/counter/wrap/reconnect/independence PASS; 60 KM84, 166 SME, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions PASS. SOUND-07C ISOLATED_CI_VERIFIED. Изолированная проверка не заменяет полную сборку SDK и прослушивание.  полный SDK/build, WAV, акустика NOT_RUN; формальная приёмка 9/63. Далее: проверить CI; SOUND-07D — сверить оставшиеся штатные ЭПК/КЛУБ сигналы и реестр публикаций, затем SOUND-08A (карта WAV, без переключения SoundDir до минимального полного банка). Рекомендуемый Sol Medium; повышение только для отдельного исследования ядра/неоднозначной акустики.


## SOUND-07D — итог / следующий этап

Статус: STATIC_AUDIT_AND_CI_VERIFIED (резервирование, не активация КЛУБ). Технический коммит `77edf90f0dc73a8d266fbc6acd69b6b8c7d9fa43`: baseline 50851181162, control access 50851181091, legacy inventory 50851181137 — SUCCESS. ID 1644/1645 уникальны в vl80s-signals.h и безусловно обнуляются. 337 действующих публикаций, 2 зарезервированных, хвост 1646–2399 (754), массив 2400. ЭПК 297–299/1384–1385 сохранены. Полная сборка SDK, прослушивание и активация КЛУБ NOT_RUN; формальная приёмка не изменена (9/63). Далее SOUND-08A — сначала код. Переиспользовать существующий реестр SignalID: уточнить программный контракт событий и параметров, реализовать недостающую логику через штатный SoundManager и проверить адреса и поведение тестами. Для будущего банка фиксировать ожидаемые имена WAV, режим и позицию без поиска файлов; отсутствующие WAV не блокируют реализацию. Подбор WAV и сверка источников/лицензий отложены до комплектования банка владельцем. Рабочий SoundDir не переключать до готовности минимального банка. Работать в Instant небольшими пакетами. Архив R5 и ядро не менять.


## Обязательное сопровождение дерева статусов

Этот документ является контрольной точкой текущей разработки **самого локомотива ВЛ80С**. При завершении каждого технического пакета (программного, испытательного или документального) сверять и обновлять фактические показатели, текущий этап, результаты проверок, открытые ограничения и следующий пакет. Синхронизировать `README.md`, `CURRENT_CONTEXT.md`, `NEXT_TASK.md` и журнал `docs/RRS110_PROGRESS.md` там, где изменились сведения. Отсутствие нового теста или изменения метрики указывать явно; формальную приёмку и результаты живого запуска не предполагать.

**Граница ответственности:** правим только локомотивные исходники/оборудование/конфигурацию/ресурсы. Общее ядро симулятора RRS, его SoundManager, TCP-сервер и общие библиотеки не изменяем; вопросы автору — в `docs/RRS_UPSTREAM_ISSUES.md`. Архив R5 неизменяем. Для SOUND ресурсы WAV подбираются отдельно владельцем, отсутствие записей не останавливает разработку C++.

**Документальная контрольная точка:** добавлено обязательное правило сопровождения статусов; показатели готовности и техническая приёмка этим изменением не меняются.


## SOUND-08A.3a — аудит штатных звуковых интерфейсов

Закреплённый RRS 894087875ce9277236f5fa391154b148a6758da1: ACMotorFan и ACMotorCompressor имеют один sound_state, состояние по питанию либо порогу 0.5 omega0, pitch=Y[0]/omega0; локальный VL80PhaseSplitter имеет порог 0.35 omega0 и pitch clamp 0..1.2. TrainHorn имеет штатные сигналы. SoundManager читает Filename, LocalPosition, PlayOnStart и применяет volume/pitch. Не изменять ядро. Следующий шаг SOUND-08A.3b: проверить публичные getters оборотов/питания и контракт событий, затем реализовать локальные START/STOP без дублирования LOOP. WAV не блокируют код. Статический аудит, сборка/акустика NOT_RUN; формальная приёмка 9/63 без изменений.


## SOUND-08A.3b — публичный контракт вспомогательных машин

STATIC_AUDITED: ACMotorFan/ACMotorCompressor публично предоставляют isPowered(), getSoundState(), getSoundSignal(); вентилятор также isReady(). Отдельного getOmega() в этих классах нет. VL80PhaseSplitter предоставляет isPowered(), isReady(), getOmega(), getSoundState(), getSoundSignal(). Для локальных START/STOP использовать фронты фактического isPowered(), а не команды щитков; первоначальное состояние синхронизировать без ложного события. Существующие LOOP 244–249 сохранить; 12 дополнительных каналов пока не выделены. Отключение питания не равно остановке ротора; STOP означает начало выбега. Далее SOUND-08A.4a — локальный детектор переходов и изолированные тесты, проверить штатное кодирование событий перед публикацией. Ядро RRS не менять. Сборка и прослушивание NOT_RUN; приёмка 9/63 без изменений.


## SOUND-08A.4a — локальный детектор START/STOP

IMPLEMENTED_CI_PENDING: AuxiliaryPowerSound в vl80-apparatus-sound.h хранит два независимых native sound_state_t счётчика; первый sample без события, фронты питания, удержание, wrap и повторная доступность. Trigger::ON_SOUND/OFF_SOUND являются уровнем, не отдельными счётчиками, поэтому для раздельных событий используется штатный sound_state_t::play(). Расширен существующий CI-тест apparatus_sound_behavior.cpp для шести машин. Публикация SignalID ещё не подключена, LOOP не изменён. Далее проверить CI и интегрировать в VL80s. Полная сборка/звук NOT_RUN; приёмка 9/63.


## SOUND-08A.4b — интеграция START/STOP в ВЛ80С

IMPLEMENTED_CI_PENDING: шесть независимых детекторов на секцию; 1646–1657 (МВ1–4, МК, ФР, пары START/STOP), питание из isPowered(), существующие LOOP 244–249 без изменений. Массив 2400, хвост 1658–2399 (742). XML/WAV ещё не подключены. Предыдущий 08A.4a: baseline 50872150478 и legacy 50872150603 SUCCESS, control access 50872150437 на момент проверки IN_PROGRESS. Далее CI и проверка XML/публикаций. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро и R5 не изменены.


## SOUND-08A.4c — CI и проект XML вспомогательных машин

Коммит 5f1f1a33b646899ac4cfed42d8ab435bf241fcb2: baseline 50872337493, control access 50872337593, legacy 50872337558, SME 50872337552 SUCCESS. Изолированные проверки подтверждены, полная сборка/прослушивание NOT_RUN. Создан docs/sound-drafts/auxiliary-sounds.xml (18 привязок, 12 событий + 6 LOOP), не активный банк. Имена MV/MK по TWS, FR-start/loop/stop предложены (FR-pusk/stop из TWS требуют согласования); координаты 0 0 0 и gain 1 временные, не физическая калибровка. SoundDir и активный sounds.xml не изменены. Карта дополнена 12 публикациями. Далее SOUND-08A.5a — проверить звуковые переходы свистка/тифона штатного TrainHorn и реализовать локальные события при необходимости. Приёмка 9/63.


## SOUND-08A.5a — свисток и тифон START/STOP

IMPLEMENTED_CI_PENDING: TrainHorn штатно публикует уровень команды и volume=clamp(pFL/p_nom,0,1), два LOOP 201/202 сохранены. Добавлены локальные независимые события 1658–1661, фронты native state при положительной громкости, громкость события фиксируется при переходе. При нулевом давлении STOP может быть неслышимым; акустическая настройка OPEN. Тест расширен на громкость события. Хвост 1662–2399 (738). XML не активирован. Далее CI и черновые привязки. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро не изменено.


## SOUND-08A.5b — черновой XML свистка и тифона

Создан docs/sound-drafts/horn-sounds.xml: 6 уникальных привязок, 201/202 LOOP и 1658–1661 START/STOP. Имена по TWS, координаты и gain предварительные. Активный SoundDir не изменён. Карта публикаций дополнена четырьмя событиями. CI 5b98238: SME 50878135809 и legacy 50878135813 SUCCESS; control access 50878135911 и baseline 50878135953 IN_PROGRESS на момент проверки. Далее SOUND-08A.6a — отдельный слой перестука колёс; существующий шум движения и ТЭД не дублировать. Полная сборка/прослушивание NOT_RUN; приёмка 9/63.


## SOUND-08A.6a — независимый перестук колёс

IMPLEMENTED_CI_PENDING: WheelClatterBand, 14 ID 1662–1675, абсолютная скорость, один активный диапазон, старт 5 км/ч, выключение ниже 4.5, гистерезис ±0.5 на границах, последний диапазон насыщается выше 140, нечисловая скорость выключает слой. Тесты границ, обратного движения, остановки, всех диапазонов. Штатные ТЭД и шум движения сохранены. Параметры предварительные; не моделирует реальные стыки пути. Horn 5b98238: все четыре CI SUCCESS. Хвост 1676–2399 (724). Далее CI и XML перестука. Полная сборка/прослушивание NOT_RUN; приёмка 9/63. Ядро/R5 не изменены.


## SOUND-08A.6b — XML перестука и актуализация плана

DRAFT: docs/sound-drafts/wheel-clatter-sounds.xml, 14 уникальных LOOP 1662–1675; Perestuk/5-10.wav ... 130-140.wav. Координаты и gain предварительные. Активный банк не изменён. Всего 38 черновых привязок (18 auxiliary + 6 horn + 14 clatter). Реестр дополнен 14 индексными публикациями. 927dd3e: SME 50878655589 и legacy 50878655631 SUCCESS; baseline 50878655598 и control access 50878655575 IN_PROGRESS при проверке. SOUND-08A.4b и 08A.5a четыре CI SUCCESS каждый; полный SDK и прослушивание NOT_RUN. Хвост 1676–2399 (724), приёмка 9/63. Далее SOUND-08A.7a — аудит оставшихся пневматических и электрических звуков, без дублирования существующих writers; приоритет коду, ядро/R5 не менять.


## SOUND-08A.7a — аудит аппаратов и масляный насос

927dd3e: baseline 50878655598, control 50878655575, SME 50878655589, legacy 50878655631 SUCCESS. Краны 395 (6), 254 (3), блокировка (5), токоприёмник и ГВ уже публикуют native sounds; не дублировать. VL80OilPump: публичный isPowered, native LOOP по omega > 0.20 omega_nom, pitch по speed_ratio. Добавлены START/STOP 1676/1677 через проверенный локальный детектор, LOOP сохранён. IMPLEMENTED_CI_PENDING. Хвост 1678–2399 (722). Вспомогательный компрессор: обнаружены aux_compr и aux_compr_motor, но точный upstream compressor.h по первому пути не найден (404); далее уточнить API и фактическую скорость/питание, не использовать тумблер как звук мотора. Полный SDK/прослушивание NOT_RUN; приёмка 9/63. Ядро/R5 не изменены.


## SOUND-08A.7b — КБ-1В / П11М

IMPLEMENTED_CI_PENDING: local compressor.h getOmega() returns input shaft speed getY(0)*ip; P11M Unom=50 V, KB-1V ip=6.2. Mirror actual U_aux_compr before motor input, no physics writes. START/LOOP/STOP 1678–1680. Acoustic provisional thresholds U>1 V, omega>5 rad/s, reference 100 rad/s, pitch 0.5–1.5; not claimed nominal RPM. Invalid values silence/reset. Existing tumbler sounds preserved. Tail 1681–2399 (719). Next verify CI and XML/register oil pump + KB-1V; full SDK/listening NOT_RUN, acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.7c — XML масляного насоса и КБ-1В

DRAFT: docs/sound-drafts/oil-pump-aux-compressor-sounds.xml, 6 unique bindings 1512,1676–1680. 44 draft bindings total; 33 new IDs and 11 legacy IDs. Register appended 5 publications. Oil pump f7be5cc all four CI SUCCESS (SME 50879131102, legacy 50879125758, baseline 50879125760, control 50879125852). KB-1V 3b3104b legacy 50879923345 SUCCESS; SME 50879923398, baseline 50879923391, control 50879923412 IN_PROGRESS at check. Active SoundDir unchanged; provisional gain/position/filenames. Tail 1681–2399 (719). Next SOUND-08A.8a audit actual wheel slip/brake friction and coupling state APIs; no synthetic events from command alone. Full SDK/listening NOT_RUN; acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.8a — трение тормозных колодок

IMPLEMENTED_CI_PENDING: native BrakeMech getBrakeTorque(0/1), wheel_omega[0..3], independent bogie LOOP 1681/1682. Acoustic proxy sum abs(M*omega), mute <=100 W, gain sqrt(P/100000) clamped to 1, fixed pitch. Provisional calibration, not measured acoustics. No physics feedback, pure RT without shoe torque silent, stationary wheels silent. Tests zero torque/speed, reverse, saturation. Tail 1683–2399 (717). Next verify native codec parameter order, CI and XML; then wheel slip audit. Full SDK/listening NOT_RUN, acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.8b.1 — исправление native codec

Pinned RRS common-headers/sound-signal.h: createSoundSignal(char state,float volume,float pitch=1). Исправлены локальные ошибки порядка аргументов: brake friction gain -> volume, pitch=1; KB-1V volume=0.999, ratio -> pitch. Добавлены native codec roundtrip assertions. CI_PENDING; полный SDK/listening NOT_RUN. Vehicle API предоставляет velocity, wheel_omega, rk, Q_a/Q_r; для юза требуется сверить знаки и фактическую формулу slip в ядре read-only, не считать нормальное упругое проскальзывание юзом. Новых ID нет, хвост 1683–2399 (717). Далее SOUND-08A.8b.2 audit wheel-rail slip convention. Core/R5 unchanged; acceptance 9/63.


## SOUND-08A.8b.2 — звук юза

IMPLEMENTED_CI_PENDING. Pinned Vehicle:: integration slip=w*rk[i]-v, friction reduced psi/(1+tanh(abs_slip)). Local wheelSlideGain uses signed speed deficit in direction of travel, min body speed 0.5 m/s, acoustic deadband max(0.5 m/s,10% abs(v)), gain clamp((deficit-deadband)/3,0,1). Provisional acoustic calibration, not adhesion physics. Max of two axles per bogie; IDs 1683/1684, codec state/volume/pitch. Tests rolling, small slip, overspeed, locked wheel both directions, standstill, partial slide, invalid radius. Tail 1685–2399 (715). Next CI and traction slip audio. Core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.8c — звук боксования

IMPLEMENTED_CI_PENDING: wheelSpinGain uses actual Q_a[axle+1] from traction motor torque, requires torque and omega same sign, signed excess omega*r-v in rotation direction, supports standstill spin. Same provisional acoustic deadband max(0.5 m/s,10% abs(v)), gain clamp((excess-deadband)/3,0,1). Independent bogie max, IDs 1685/1686. Tests rolling, small slip, both directions, standstill, zero/opposing torque, slide. Opposite-direction wheel rotation may overlap slide audio; runtime calibration OPEN. Previous 74cbbf0 baseline and legacy SUCCESS, control pending at check. Tail 1687–2399 (713). Next coupling native API audit, CI and XML/register. Core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.8d — СА-3

IMPLEMENTED_CI_PENDING: pinned Coupling isCoupled/getCurrentForce/getCurrentShift; JointCouplingSA3 signed shift positive tension, negative compression. Local CouplingSound per end, events connect/disconnect/tension/compression IDs 1687–1694. Initial sync silent, force entry >10 kN, release <5 kN, gain abs(force)/100 kN capped .999; provisional acoustic calibration. Suppress load event on connection transition; uncoupled compression possible. Both vehicles may publish same joint event; spatial duplicate mitigation OPEN, no core changes. Tests initial sync, sustained load, reversal, coupling, loss availability. Tail 1695–2399 (705). Next CI, XML/register, mechanical regression. Full SDK/listening NOT_RUN, acceptance 9/63, R5 unchanged.


## SOUND-08A.8e — механические XML-привязки

STATIC_DRAFT_VERIFIED: 14 unique header IDs 1681–1694, 6 LOOP + 8 event bindings; all five draft XML files contain 58 distinct IDs (47 new, 11 existing). Register +14. CI 4124fba SME 50882661431 and legacy 50882661408 SUCCESS; baseline 50882661421 and control 50882661394 IN_PROGRESS at check. Active bank unchanged. Next SOUND-08A.8e.2 verify completed CI, inspect actual wheel/radius indexing and codec saturation, resolve failures before further features. Full SDK/listening NOT_RUN; provisional positions/gain, duplicate joint events OPEN. Tail 1695–2399 (705), acceptance 9/63. Core/R5 unchanged.


## SOUND-08A.8e.2 — изолированная регрессия механических звуков

ISOLATED_CI_VERIFIED: technical 4124fba all four SUCCESS: SME 50882661431, legacy 50882661408, control 50882661394, baseline 50882661421. Static indexing verified against vl80s-step-brakes-equipment.cpp (FWD wheel_omega[0,1], BWD [2,3], Q_r[1..4]), vl80s-step-traction.cpp Q_a[i+1], pinned Vehicle:: wheel loop rk[i] and incremented Qa/Qr iterators. Native sound-signal.h clamps volume to 0.999 and pitch 0.49..2.0; gain=1 safe. 58 draft IDs unique, 705 tail reserve. Full locomotive SDK build/listening NOT_RUN; opposite rotation overlap, duplicated joint events and acoustic calibration OPEN. Next SOUND-08A.9a audit existing electrical apparatus and pneumatic sound coverage against EP1M/VL60, prioritize missing actual-state publications; no core or R5 changes. Acceptance 9/63.


## SOUND-08A.9a — аудит электрических аппаратов

STATIC_AUDITED: 35 existing publications across LK51–54 (4), excitation 46–47 (2), contactors 31–34 (4), K135 (1), brake switch (2), TRT153/155 (2), RMT (1), RP1–4 (4), BRD61/62 (2), RZ88 (1), RPT1–4 (4), RTV1/2 (2), VZ104 (3), KEP6 (3). Native Trigger/Relay/valve or actual-state mirrors. EKG one/auto, reversor, pantograph and GV also already published; no duplicate implementation. This is source coverage, not WAV/runtime acceptance. Next SOUND-08A.9b inspect remaining actual apparatus state fields and native API; compare EP1M/VL60 semantics before assigning IDs. Draft bindings 58 = 49 new IDs 1646–1694 + 9 existing (corrects earlier 47/11 count). Tail 1695–2399 (705). No code changes, core/R5 unchanged; full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.9b — контакторы охлаждения

IMPLEMENTED_CI_PENDING: actual VL80TransformerCoolingControl getters 129/130/133/247 -> independent native Trigger mirrors 22–25, IDs 1695–1698. Existing 22 mirrors preserved, test arrays expanded to 26. No command-derived synthetic relay states, no motor audio replacement. Tail 1699–2399 (701). Next verify CI and audit EKG/reversor. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9c — привод ЭКГ

IMPLEMENTED_CI_PENDING: existing native ONE/AUTO events on completed mechanical commutation preserved. New ID 1699 LOOP uses local isDriveMoving(): dir != 0, timer started, no stuck fault. Discrete movement proxy, not measured RPM; no physics changes. Reversor KM handle and brake switch publications preserved; physical reversor audit remains open. Tail 1700–2399 (700). Next verify CI and pneumatic coverage. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9d — пневматические аппараты

IMPLEMENTED_CI_PENDING: 71 existing publications (7 cocks and 7 hoses x3, 2 electrovalves x3, 3 shutoffs x3, 395 x6, 254 x3, brake lock x5). Pinned PneumoRelay::preStep QFL=-Qfill, QPIPE=Qfill-Qatm; local relayExhaustGain recovers Qatm=-QFL-QPIPE, ID1700 LOOP, provisional reference .005 native flow units, deadband 1e-6. Tests fill, reverse transfer, zero, exhaust, saturation. AirDistributor exhaust not inferred until concrete module balance audited. Tail 1701–2399 (699). Next donor comparison and AD audit. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9e.1 — исправление контракта регрессии

Baseline 50883998216 on 72730a7 FAILED: test_rt_protection_sound_contract hardcoded 22 observers after 9b expanded to 26. Updated active tests/test_project_contracts.py to require 26 slots and verify all four cooling IDs, unique publications and actual getters, preserving old RT assertions. No production changes. EP1M donor relay.wav and revers*.wav, VL60 ekg-8g_rp.wav / ekg-8g_auto.wav are resource candidates only; no numeric ID copying. Next verify CI before 9e.2 semantic comparison / VR483 audit. Full SDK/listening NOT_RUN, core/R5 unchanged, acceptance 9/63.


## SOUND-08A.9e.2 — VR483 atmospheric exhaust audit

STATIC_AUDITED: pinned AirDist483 preStep computes local Q_kdr_atm, Q_kdr_atm_dop, Q_bc_atm. External AirDistributor API exposes only BP/BC/SR flows. Summing QBP+QBC+QSR+Q[RK]+Q[ZK]+Q[KDR] cancels internal transfers and equals negative total atmospheric exhaust; internal storage flows are private, so external balance alone is insufficient. No synthetic exhaust publication, no new ID. Upstream proposal (not defect): expose actual total atmospheric exhaust or native sound signal in AirDist483; author owns core. Baseline 50884266269 SUCCESS on 90cbbae; control 50884266378 pending at audit. Next 9f inspect physical reversor and remaining actual-state gaps; 9g XML/regression. Tail 1701–2399 (699), full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-08A.9f — physical reversor boundary

STATIC_AUDITED: tractionDirection() maps traction_cmd_revers_pos directly to -1/0/+1; tractionFieldBeta() maps OP1/2/3 to field ratios. No independent physical reversor state in VL80s owner or active reversor model in tree. KM84 handle sounds are not physical power reversor events. Brake switch actual position mirrors slots 4/5 already exist. Do not synthesize physical reversor sound from command; future separate locomotive equipment modeling task (not upstream defect), including actual position, transition and interlocks, requires electrical design review. No new ID or production change. Baseline 50884266269 and control 50884266378 SUCCESS on 90cbbae. Next 9g consolidate six new IDs 1695–1700 XML and publication register, verify codec and CI. Tail 1701–2399 (699); full SDK/listening NOT_RUN, acceptance 9/63.


## SOUND-OPT — индивидуальное отключение звуков в XML

Решение разработчика: один основной редактируемый XML звукового банка; каждый Sound можно исключить индивидуально до загрузки ресурсов. Приоритет — отсутствие загрузки WAV, создания буфера и источника для отключённой записи, а не нулевая громкость. Не вводить неподдерживаемый Enabled в штатный XML: сначала проверить pinned SoundManager; совместимый базовый способ — исключение/комментирование целого блока Sound, либо локальный генератор XML при необходимости. Сохранять SignalID и алгоритмы, не менять ядро RRS. Не расширять второстепенные звуки до аудита RAM/CPU. SOUND-08A.9g: завершить черновые привязки с индивидуальным отключением, не активировать неполный банк; проверить загрузчик и затем измерить ресурсы. Runtime memory verification OPEN.


## SOUND-08A.9g.1 — XML opt-out and final six draft bindings

Pinned SoundManager loadSounds does not read Enabled. It iterates Sound nodes, resolves Filename, uses loaded_sounds cache or loads resource. Never deploy authoring XML directly. New docs/sound-drafts/apparatus-extra-sounds.xml contains six IDs 1695–1700, Enabled=0 by default; all six excluded until local generator or upstream support exists. CSV updated, 1679 codec expression corrected. Proposal to upstream: optional Enabled integer 0/1 default 1, skip before resource lookup/allocation. No core edits. Next 9g.2 local offline generator and tests, then resource audit; no further secondary sounds. Full SDK/listening/RAM NOT_RUN. Tail 699.


## SOUND — заморозка расширения (решение разработчика)

Не добавлять новые звуковые каналы, алгоритмы и SignalID без отдельного разрешения разработчика. Сохранить существующие реализации и адреса. Разрешены исправления дефектов, завершение XML-привязок, индивидуальное Enabled=0/1 через совместимый генератор, тесты, оптимизация RAM/CPU и акустическая настройка. Следующий этап SOUND-08A.9g.2, затем ресурсный аудит и испытания. Не активировать неполный банк, ядро RRS и R5 не менять. Резерв 1701–2399 не является целью заполнения.


## SOUND-08A.9g.2 — offline XML filter

IMPLEMENTED_TEST_PENDING: tools/generate_sound_xml.py source destination filters Enabled=0, strips Enabled=1, defaults absent to 1, rejects invalid/duplicate flags, atomically writes distinct output. Python 3.9+ standard library. Tests: python tests/test_sound_xml.py. No active bank change, no new IDs, no RRS core changes. Next run tests and resource audit. Do not deploy incomplete draft. Freeze remains active.


## SOUND-08A.9g.3 — local filter behavior verified

Local Python execution of reproduced generator function passed filter/default/strip, invalid and duplicate flags preserving output, same-path protection, all-disabled output. Exact repository test suite and full SDK build remain pending. Pinned sound-signal.h confirms bool overload createSoundSignal(bool is_play); EKG call valid. No production changes. Next SOUND-OPT-01 resource audit; sound expansion frozen.


## SOUND-OPT-01a — static buffer reuse audit

Pinned RRS SoundManager caches ASound by dir_path + Filename string. Cache hit uses ASound copy constructor; asound.cpp copies buffer_ IDs and calls alGenSources(1), so same exact path shares OpenAL buffer IDs but has independent source. Six inactive draft XMLs: 64 bindings, 46 distinct filename strings. Counts are potential, not active resources. Two identical sections using same resolved path may share buffers in same manager, but each binding creates source. RAM/CPU measurement and buffer lifetime review pending. No new sounds, no active bank or core edits. Next SOUND-OPT-01b source count and lifetime audit.


## SOUND-OPT-01b — upstream resource lifetime questions (static)

Pinned RRS 8940878: ASound copy constructor copies buffer_ and wavData_ pointers; destructor calls deleteWAVEDataContainers, alDeleteSources and alDeleteBuffers. SoundManager stores raw ASound pointers and its destructor only destroys context and closes device. Questions for author: ownership of shared buffers, release of ASound/log objects and behavior on repeated vehicle loading; not confirmed runtime leaks. MaxSources default 65535, clamped 1..1000000, passed as ALC_MONO_SOURCES request, not measured capacity. Context attribute list has two elements with no explicit terminating zero: ask author to verify API contract. Do not edit core. Runtime tests pending. Next SOUND-OPT-01c offline bank inventory and measurement procedure; no new channels.


## SOUND-OPT-01c — offline WAV inventory

IMPLEMENTED_TEST_PENDING: tools/audit_sound_bank.py config.xml bank_directory prints JSON inventory, enabled/disabled counts, exact filename reuse, PCM size estimate, SHA256 identical file groups, missing/unreadable files. Read-only; standard Python wave supports PCM formats supported by installed Python, not all RRS WAV variants. Incomplete inventory returns exit 1. Tests tests/test_audit_sound_bank.py written, not executed. No new IDs, no active bank changes. Next run exact tests and prepare runtime measurement procedure.


## SOUND-OPT-01d — automated tests and measurement protocol

Baseline workflow now explicitly runs both sound Python test scripts and triggers on their tool changes. CI result PENDING, do not claim PASS until checked. Windows measurement protocol docs/SOUND_RESOURCE_TEST_RU.md. No active bank, production code, SignalID or RRS core changes. Next verify CI and proceed to bank assembly/acceptance.


## SOUND-OPT-01e — standalone regression verified

GitHub Actions 50888575279 on 006d7f3: completed success; explicit sound XML and WAV inventory test step success, standalone CMake build, five registered tests and additional brake/RT tests success. Sound feature expansion frozen; software utility work VERIFIED in standalone CI. Full RRS SDK build, working WAV bank, runtime RAM/CPU and acoustic acceptance OPEN. Do not equate standalone regression with full locomotive acceptance. Return to main locomotive work; pending sound bank and runtime acceptance tracked separately. No production changes.


## M01-I07.16 — KM84 dependency order

> Историческая запись до завершения CI и PRE-01. Актуальные границы доказательств: [карточка КМ-84](LOCOMOTIVE_REFERENCE/control-km84.md#m01-i0716--порядок-n414-и-границы-проверки). Старый следующий шаг не отменяет приоритет предрелиза.

Moved N414 calculation before N415/E115 in ControllerKM84::preStep. Same contact matrix, no changes to IDs or mechanical interlocks. Removes previous-invocation dependency on N414. Static source verification only; CI and full SDK pending. Further audit: blocked requests vs forced zero, unreachable revers_pos<0 animation branch (do not change scale without consumer audit), XML brake index bounds and angles, timer/selsyn ownership. Next KM84 mechanical interlock reference and regression. Sound expansion frozen.
