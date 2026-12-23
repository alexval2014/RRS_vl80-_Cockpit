# КЛУБ-У

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED — опциональный теневой расчёт; полная сборка KLUB ON и применение полномочий OPEN.

## Навигация по исходникам

- [docs/KLUB_05_4_SME_EPK_AUDIT_RU.md](../../docs/KLUB_05_4_SME_EPK_AUDIT_RU.md)
- [docs/KLUB_05_5_SME_TRANSPORT_RU.md](../../docs/KLUB_05_5_SME_TRANSPORT_RU.md)
- [third_party/ep1m-klub/IMPORT.md](../../third_party/ep1m-klub/IMPORT.md)
- [third_party/ep1m-klub/ep1m-equipment/include/klub.h](../../third_party/ep1m-klub/ep1m-equipment/include/klub.h)
- [third_party/ep1m-klub/ep1m-equipment/src/klub.cpp](../../third_party/ep1m-klub/ep1m-equipment/src/klub.cpp)

## Контракт дисплея ЭП1м и границы переноса

[2e93f47](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/2e93f47e3f7ac8ccdc8907d838f0cc7c02b71cb4) перенёс в [спецификацию пульта](../Спецификация-пульта-для-ВЛ80С.md) таблицу исходных сигналов ЭП1м (144..199), не действующую карту ВЛ80С. [c67a8a9](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c67a8a97d1f5df3f3f1f8bd2a1e2ed45b9eab88e) и [bc8e54b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/bc8e54b8301a8872934aa077b92aa3e5e90a9245) удалили legacy 193 сверхотпуска крана 254; OUT 431 сохранён. Колёса 194..199 конфликтуют с исходным контрактом дисплея, в историческом writer записаны 194..197. Нельзя считать 193..199 свободными для переносимого дисплея без аудита потребителей.

[527ab46](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/527ab4676c5fc18bad7ef4bffb8d62de2d93bdb5): у ЭП1м 181 кодирует включение ключей двух кабин: 0 — ни одной, 1 — первая, 2 — вторая, 3 — арифметически оба; достижимость 3 не установлена. По [2d3cb60](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/2d3cb60ca3bea8b4bb783356989e9f7bebf7405d) дисплей должен различать 1/2, питание 144/145 отдельно. 182 — номер лампы, не пять флагов классической АЛСН; не приравнивать 181 к локальному OUT 511. Теневой КЛУБ остаётся без полномочий; живые межсекционные блокировки, отключение питания и взаимодействие ЭПК отдельно проверяются. [Публикации безопасности](09-safety.md) · [история адресов](history/addresses.md).

## Карточки оборудования и алгоритмов

Контракт теневого расчёта описан ниже; заводские карты, сквозная интеграция и приёмка OPEN.

[← Содержание](README.md)

КЛУБ-У подключен в теневом режиме; классическая система сохраняет управление. Полная сборка и передача полномочий OPEN.

## История технических решений

- [КЛУБ-У, ЭПК и СМЕ: теневой режим и транспорт — этапы, результаты и прежние задачи](history/klub.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## Теневой контур: входы, вычисление, наблюдение

| Этап | Реализация и граница |
|---|---|
| [730b11d](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/730b11d1f610c14a1a352443257263109ad1e1d2) → [1b25592](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/1b2559297a0d3eb5b90a0934ed6a570a62f08805) | CMake `VL80_ENABLE_KLUB` по умолчанию OFF. При ON подключает отдельные цели импортированного КЛУБ и дисплея. На секцию создаются KLUB/SpeedMap; соединитель карты у кабины (length/2), длина секции и предварительный Vmax=110 км/ч. |
| [00edcc0](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/00edcc0a64aba66f5a7e3d3269e948782303e407) → [ea0a4ca](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ea0a4ca2c0dd4153e1bdedccaeeca35a15c95beb) | Входы: N0 щитка 210, координата профиля и ж.д. координата, скорость первой колёсной пары, направление, ключ ЭПК, код АЛСН, РБ/РБС с ключом. `klub_BEL->step(t,dt)` выполняет расчёт; маневровый переключатель не идентифицирован. |
| [abee7d8](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/abee7d8734783c568e6701f9b5ca6854cadaf8ce) → [84bc2a4](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/84bc2a4c58e58a542182c299a1d39f9302964e0c) | Загрузка `<route_root>/<route_dir>/topology/stations.conf`; связь SpeedMap и наличие валидных данных различаются. 300/300 — возможный fallback, не допустимая скорость ВЛ80С. Старое описание «неактивен в симуляции» заменено именно на shadow calculation. |
| [6344506](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/634450687bc4e5eed616514b4cc79ec06def753b) | Оба профиля `SafetyEquipment=CLASSIC`. Значение KLUB-U в XML означает запрос комплектации, не передачу власти; неизвестное значение и сборка OFF с запросом КЛУБ дают предупреждение, классический тракт сохраняется. В сборке ON создание/step ограничены макросом и наличием объектов, **не** выбором SafetyEquipment; запрос управляет дополнительной диагностикой. |
| [b130714](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b13071407f86a846772e8dd239e1650bde087094) / [ac06eed](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ac06eed9fa32c8424d5764e6defcdba9a5f44851) | До СМЕ журналируются фактические реверсивка, УБТ, ключ, связь/запрет; конфликт и кандидат роли не равны доказанному владению. После шага ЭПК сравниваются raw coil/traction КЛУБ, карта, физический ЭПК, СМЕ. Лог только при изменении битовой маски; не полная телеметрия каждой смены численного ограничения. |

Сверено на [инициализации](../../vl80s/src/vl80s-init-safety-devices.cpp), [расчёте](../../vl80s/src/vl80s-step-safety-devices.cpp), [конфигурации](../../vl80s/src/vl80s.cpp) рабочего HEAD 64060ff. Диагностика не управляет катушкой, ключом или командой тяги; [классическая власть](09-safety.md). Полная Linux-сборка PRE-01 подтверждена только KLUB OFF. Не принимать наличие импорта или теневого шага за рабочий дисплей.

## Исходный импорт KLUB-02.1–02.5: проверенное происхождение

[Манифест импорта](../../third_party/ep1m-klub/IMPORT.md), исторический SHA [2b86b3a](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/2b86b3aa5d1030475954fa93727572d75896ac71), исходная ревизия [ЭП1м cb0c151](https://github.com/maisvendoo/ep1m/tree/cb0c151035730c05d8eee0e6a25c026336ec4372). 23.12.2026 повторно сверены **все 61 файл**: на SHA их первого добавления, на указанном upstream SHA и на текущем рабочем 64060ff. Во всех трёх снимках совпали Git blob SHA-1 и длина каждого файла с манифестом: 61/61, суммарно 2 955 748 байт. Это независимая проверка состава/идентичности, не ревью всей физики ЭП1м и не проверка запуска. В манифесте сохранены GPL-2.0 и отдельная DSEG SIL OFL (наличие лицензии не означает завершённый лицензионный аудит всех материалов).

| Группа | Историческая веха / содержимое |
|---|---|
| БЭЛ | [321f17a](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/321f17a540fd7ffbbf36a38d4dbac70fbe49d0df) — klub.h, klub-stations.h, klub.cpp и две лицензии. |
| Дисплей | [c7cc8d4](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c7cc8d4561e179905bf98c27394b42995d70d1ad), [b4d8da3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b4d8da331d8e3e7cf3f157120d3756a859a0fd4a), [dba207c](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/dba207c146c4414f21384d4bdc177cc803bdb841), [323e4ef](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/323e4efd92e05abd506bde7e6dbeec62f19d16fd) — 11 заголовков, 10 CPP, исходный CMake: блоки top/middle/bottom/right/SAUT, скорость, направление, текст. |
| Qt-ресурсы | [8f6d81d](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/8f6d81d51ba89a30158ad4006fb8b876b73a93a3), [35b34b3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/35b34b3022539feb07fd43f272b3cf431781d6ff), [5bc20ac](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5bc20ac0a9a1cb2cd5d342be829ff80fbaf381cf), [1ae45ac](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/1ae45acb09357bbe604ff96c240baa6d3c3b2d33) — два шрифта, 16 PNG, DSEG LICENSE, res.qrc; все 18 ссылок qrc имеют соответствующие импортированные файлы. |
| Конфигурация и анимации | [94c6a67](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/94c6a67bc71c52a83ef81d615091723c38112682) — main.xml, две шкалы speed-coordinates*, CAB1/CAB2_KLUB_U.xml; идентичность не означает адаптацию к ВЛ80С. |
| Звуки | [74d47f3](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/74d47f3de04b142ea46216194be289d7b4a83d80) — epk.wav, epk_vkl.wav, klub_On.wav, klub_buttons.wav. [Звуковой статус](13-sound.md). |
| Образец интеграции | [77b981b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/77b981b79b755e6467a7fde2506dfef61a64e477) — CMake, ep1m-signals.h, три CPP: init, step и публикация. Не активная реализация ВЛ80С. |

**Граница применимости.** Исходный ЭП1м использует две катушки АЛСН и две карты SpeedMap, выбирает их по ключам ЭПК, подаёт Ucc, координаты и скорость оси соответствующего конца, РБ/РБС и режим маневров. ВЛ80С моделирует одну кабину на секцию; нельзя перенести выбор CAB1/CAB2 и шестой оси напрямую. Код оригинала БИЛ использует два отдельных входа питания 144/145, отбор УР1/УР2 и точное соответствие кода ЭПК 1/2; обновляет группы индикации по очереди. Исходные ресурсы 1024×1024 и две координатные шкалы не доказывают фактическую частоту обновления в Viewer. [Конфигурация и установка](14-config.md#klub-02--границы-импорта-ресурсов) — отдельно.
