# Межсекционные связи СМЕ

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для транспорта и маршрутизации; живой Joint и физическая проверка OPEN.

## Пневматические линии между секциями

![Расположение межсекционных линий FL, BP, BC и IL](diagrams/pneumatics/intersection.svg)

[Топология, обмен потоками и ограничения SDK](pneumo-intersection.md). Электрический транспорт СМЕ — отдельный тракт.

## Навигация по исходникам

- [.github/workflows/sme-regression.yml](../../.github/workflows/sme-regression.yml)
- [cfg/vehicles/vl80s/joint-VL80SME-VL80SME.xml](../../cfg/vehicles/vl80s/joint-VL80SME-VL80SME.xml)
- [docs/KLUB_05_4_SME_EPK_AUDIT_RU.md](../../docs/KLUB_05_4_SME_EPK_AUDIT_RU.md)
- [docs/KLUB_05_5_SME_TRANSPORT_RU.md](../../docs/KLUB_05_5_SME_TRANSPORT_RU.md)
- [joint-vl80-sme/CMakeLists.txt](../../joint-vl80-sme/CMakeLists.txt)
- [joint-vl80-sme/include/joint-vl80-sme.h](../../joint-vl80-sme/include/joint-vl80-sme.h)
- [joint-vl80-sme/src/joint-vl80-sme.cpp](../../joint-vl80-sme/src/joint-vl80-sme.cpp)
- [tests/sme_transport_behavior.cpp](../../tests/sme_transport_behavior.cpp)
- [vl80-equipment/include/vl80-sme-connector.h](../../vl80-equipment/include/vl80-sme-connector.h)
- [vl80-equipment/include/vl80-sme-signals.h](../../vl80-equipment/include/vl80-sme-signals.h)
- [vl80-equipment/include/vl80-sme-transport.h](../../vl80-equipment/include/vl80-sme-transport.h)
- [vl80-equipment/src/vl80-sme-connector.cpp](../../vl80-equipment/src/vl80-sme-connector.cpp)
- [vl80s/src/vl80s-init-sme.cpp](../../vl80s/src/vl80s-init-sme.cpp)
- [vl80s/src/vl80s-step-aux-sme.cpp](../../vl80s/src/vl80s-step-aux-sme.cpp)
- [vl80s/src/vl80s-step-brake-sme.cpp](../../vl80s/src/vl80s-step-brake-sme.cpp)
- [vl80s/src/vl80s-step-sme.cpp](../../vl80s/src/vl80s-step-sme.cpp)
- [vl80s/src/vl80s-step-traction-sme.cpp](../../vl80s/src/vl80s-step-traction-sme.cpp)

## Карточки оборудования и алгоритмов

Реализация транспортного слоя разобрана ниже; заводская сверка и сквозная динамика остаются OPEN.

[← Содержание](README.md)

- [Межсекционные пневматические соединения](pneumo-intersection.md) — локальная топология SOURCE_REVIEWED, SDK/joint OPEN.

## M01-I06 — команды соединителей и запрет КМ-84

[Карта адресов](cockpit-address-map.md) и [XML-профили](14-config.md): COMMON 192/193, 0 — разъединить, 1 — отпускание/нет новой команды, 2 — соединить. В `stepSME` команды маршрутизируются к соответствующему соединителю; прежний путь клавиатуры для этих устройств отключён. Значение команды не подтверждает соединение. Число 193 относится здесь к **ControlID**, не к прежнему **SignalID** сверхотпуска.

[CI 50795693709](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693709) для [295c390](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/295c390d872096696f3a6eb3b628b8970a92221a): 166 проверок СМЕ, 9 сочетаний команд; [baseline CI](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693969) зелёный. Проверка изолированная; живые Joint, TCP, клавиатура и свежесть команд остаются открыты. В более позднем [ff14590](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ff14590345564d3735c9970d194a0f230cd40b42) запрет соседней секции учитывается перед публикацией состояния КМ-84; это отдельный контракт, не результат предыдущего CI.

## Сессия РТ и теневое наблюдение

[3b7ce25](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/3b7ce253356947d3480ca5a7d3c4421570e63bf9) добавил `brake_rt_observed_session` из локальной либо принятой сессии СМЕ; история ACK ограничена допустимым источником, ролью и сессией. Теневой адаптер снимает состояния до/после силового шага; смена источника при demand и потеря пары различаются. [Контракт и CI](rt-preparation.md) не подтверждают фактическое расписание Joint, свежесть кадров или готовность пары. Старое управление не заменено.

## История технических решений

- [Реостатное торможение и замещение — этапы, результаты и прежние задачи](history/rt.md)
- [КЛУБ-У, ЭПК и СМЕ: теневой режим и транспорт — этапы, результаты и прежние задачи](history/klub.md)
- [Межсекционные связи I06 и сопутствующие защиты — этапы, результаты и прежние задачи](history/sme.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## Транспорт KLUB-05.5–05.6 (модель, не заводская схема)

[ac06eed](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ac06eed9fa32c8424d5764e6defcdba9a5f44851) диагностировал отсутствие симметричного обмена (блок старого Joint был закомментирован). [a328307](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/a32830724cfadb358efb83150edeab658402c7dd) восстановил обмен только по явному списку симметричных полей; провода E*_IN/OUT передаются отдельно. При разъединении входы СМЕ обнуляются. `sectionCountAllowed`: оба счётчика конечные целые 0..3, сумма ≤4; ноль допускается на старте до распространения счётчиков. TTL — переходы между секциями, **не таймер свежести**. Локальный источник с реверсивкой принимается без входящего запрета или конкурирующего валидного TTL. Ведомая принимает совпадающие и односторонние запрет и пакет; конфликт даёт None, отражения обратно источнику нет; тяга/ВМ TTL=4, РТ=1. Отключённые входы не учитываются. Источник: [транспорт](../../vl80-equipment/include/vl80-sme-transport.h), [детальный аудит](../KLUB_05_5_SME_TRANSPORT_RU.md).

[ecfaf19](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ecfaf19fce59abe1a00c69329849d64057505bbe) сначала ограничил РТ единственным соседом; [51afe45](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/51afe45cbb7b392194422e8d63c7296a83193606) заменил эту эвристику на rear-to-rear (признак заднего порта, не уникальный заводской ID пары). [e301784](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e301784513ba2d3ae78db6341415228b8b8215c6) добавил ненулевой uint32 session и ACK той же сессии. ACK означает принятие команды, не создание тормозного усилия. Для ведущего разрешение тяги проверяется через валидную команду СМЕ и ключ ЭПК, ведомая не требует второго активного ключа ([a352a05](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/a352a05647e43d176864ac7492f5fdca8df62cc6)); отдельное разрешение РТ и поведение при потере пары см. [замещение](brake-interaction.md). Контракты транспорта и сессии сверены на рабочем HEAD 64060ff.

[Проверка транспорта и защёлки](16-validation.md#исторические-ci-транспорта-и-защёлки-рт): 567 и 12 проверок автономного C++17, не испытание состава. В частности конфликт источников проверялся после распространения в тестовой линейной цепочке, не как доказательство немедленного разрешения конфликтов реальным RRS.

[Историческая граница R5/современного транспорта](history/recovery-r5-signals.md#архитектурные-различия-по-пяти-cpp): старые максимум TTL/feedback всех соседей заменены выбором стороны, пары и подтверждённой сессии. Не возрождать архивный алгоритм.

[Сверка R5](history/recovery-r5-device-interfaces.md): 46 прежних уникальных слотов0–45 сохранены в enum (два имени для0), текущие поля RT_PAIR_PORT46/ACK47/SESSION48/ACK_SESSION49; NUM_VL80_SME_SIGNALS=100. initSME устанавливает PAIR_PORT=1 только заднему коннектору. Статическое подтверждение, не сквозная проверка физического Joint.

[Первоначальная разводка ТП/СМЕ](history/recovery-r5-pantograph-origin.md#что-сохранено-в-текущем-коде): прямые и перекрёстные провода, текущие ограничения заднего порта, без новой динамической проверки.

[Первые Joint и сигналы ТП](history/pre-r5-pantograph-sme.md#последовательность): первоначальный общий обмен заменён восемью явными парами; исторический двойной BWD в блокировке реверса уже исправлен в рабочем коде, не переносить в текущие дефекты.
