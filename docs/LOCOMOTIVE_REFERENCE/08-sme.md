# Межсекционные связи СМЕ

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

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

OPEN — заполнить по исходникам и первичным техническим материалам. Не считать наличие файла доказательством реализации или приемки.

[← Содержание](README.md)

- [Межсекционные пневматические соединения](pneumo-intersection.md) — локальная топология SOURCE_REVIEWED, SDK/joint OPEN.

## M01-I06 — команды соединителей и запрет КМ-84

[Карта адресов](cockpit-address-map.md) и [XML-профили](14-config.md): COMMON 192/193, 0 — разъединить, 1 — отпускание/нет новой команды, 2 — соединить. В `stepSME` команды маршрутизируются к соответствующему соединителю; прежний путь клавиатуры для этих устройств отключён. Значение команды не подтверждает соединение. Число 193 относится здесь к **ControlID**, не к прежнему **SignalID** сверхотпуска.

[CI 50795693709](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693709) для [295c390](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/295c390d872096696f3a6eb3b628b8970a92221a): 166 проверок СМЕ, 9 сочетаний команд; [baseline CI](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693969) зелёный. Проверка изолированная; живые Joint, TCP, клавиатура и свежесть команд остаются открыты. В более позднем [ff14590](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ff14590345564d3735c9970d194a0f230cd40b42) запрет соседней секции учитывается перед публикацией состояния КМ-84; это отдельный контракт, не результат предыдущего CI.

## История технических решений

- [Реостатное торможение и замещение — этапы, результаты и прежние задачи](history/rt.md)
- [КЛУБ-У, ЭПК и СМЕ: теневой режим и транспорт — этапы, результаты и прежние задачи](history/klub.md)
- [Межсекционные связи I06 и сопутствующие защиты — этапы, результаты и прежние задачи](history/sme.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.
