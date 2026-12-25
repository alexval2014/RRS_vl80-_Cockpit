# Реостатное торможение

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: INVENTORY. Наличие перечисленных файлов подтверждено на базовом SHA из оглавления; назначение по имени файла предварительное.

## Наглядные материалы

![БУРТ-125](diagrams/rheostatic/burt125.svg)

[Расчётные стенды БУРТ, ВУВ, БТР, НБ-418К6](interactive/index.html) (скачать HTML и открыть в браузере). Остальные схемы и графики встроены в карточки ниже.

## Навигация по исходникам

- [cfg/vehicles/vl80s/BURT-125.xml](../../cfg/vehicles/vl80s/BURT-125.xml)
- [cfg/vehicles/vl80s/brake-interaction-vl80s.xml](../../cfg/vehicles/vl80s/brake-interaction-vl80s.xml)
- [cfg/vehicles/vl80s/brake-resistor-vl80s.xml](../../cfg/vehicles/vl80s/brake-resistor-vl80s.xml)
- [cfg/vehicles/vl80s/brake-switch-49-50.xml](../../cfg/vehicles/vl80s/brake-switch-49-50.xml)
- [tests/brake_latch_behavior.cpp](../../tests/brake_latch_behavior.cpp)
- [vl80-equipment/include/vl80-brake-interaction.h](../../vl80-equipment/include/vl80-brake-interaction.h)
- [vl80-equipment/include/vl80-brake-latch.h](../../vl80-equipment/include/vl80-brake-latch.h)
- [vl80-equipment/include/vl80-brake-resistor.h](../../vl80-equipment/include/vl80-brake-resistor.h)
- [vl80-equipment/include/vl80-brake-switch.h](../../vl80-equipment/include/vl80-brake-switch.h)
- [vl80-equipment/include/vl80-burt125.h](../../vl80-equipment/include/vl80-burt125.h)
- [vl80-equipment/include/vl80-vuv60.h](../../vl80-equipment/include/vl80-vuv60.h)
- [vl80-equipment/src/vl80-brake-interaction.cpp](../../vl80-equipment/src/vl80-brake-interaction.cpp)
- [vl80-equipment/src/vl80-brake-resistor.cpp](../../vl80-equipment/src/vl80-brake-resistor.cpp)
- [vl80-equipment/src/vl80-brake-switch.cpp](../../vl80-equipment/src/vl80-brake-switch.cpp)
- [vl80-equipment/src/vl80-burt125.cpp](../../vl80-equipment/src/vl80-burt125.cpp)
- [vl80-equipment/src/vl80-vuv60.cpp](../../vl80-equipment/src/vl80-vuv60.cpp)
- [vl80s/src/vl80s-brake-interaction-output.cpp](../../vl80s/src/vl80s-brake-interaction-output.cpp)
- [vl80s/src/vl80s-init-brake-interaction.cpp](../../vl80s/src/vl80s-init-brake-interaction.cpp)
- [vl80s/src/vl80s-init-rheostatic-brake.cpp](../../vl80s/src/vl80s-init-rheostatic-brake.cpp)
- [vl80s/src/vl80s-rheostatic-brake-output.cpp](../../vl80s/src/vl80s-rheostatic-brake-output.cpp)
- [vl80s/src/vl80s-step-rheostatic-brake.cpp](../../vl80s/src/vl80s-step-rheostatic-brake.cpp)

## Карточки оборудования и алгоритмов

OPEN — заполнить по исходникам и первичным техническим материалам. Не считать наличие файла доказательством реализации или приемки.

[← Содержание](README.md)

## Подтвержденная регрессия

[CI 50549874197](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549874197) — транспорт и 12 переходов рабочей защёлки PASS. Динамика давления и переход включения РТ OPEN.

- [Взаимодействие РТ и пневматики](brake-interaction.md) — SOURCE_REVIEWED; BI-01–05 OPEN.

- [БУРТ-125](rt-burt125.md) — SOURCE_REVIEWED; BURT-01–05 OPEN.

- [ВУВ-60](rt-vuv60.md) — SOURCE_REVIEWED; VUV-01–05 OPEN.

- [Тормозные переключатели 49/50](rt-brake-switch.md) — SOURCE_REVIEWED; BSW-01–05 OPEN.

- [Контакторы возбуждения 46/47](rt-excitation-contactors.md) — SOURCE_REVIEWED; EXC-01–06 OPEN.

- [БТР-171 и К31–34](rt-brake-resistors.md) — SOURCE_REVIEWED; BTR-01–06 OPEN.

- [Генераторный режим НБ-418К6](rt-generator-nb418k6.md) — SOURCE_REVIEWED; GEN-01–06 OPEN.

- [Полная последовательность РТ и матрица испытаний](rt-sequence.md)

- [Регрессия запроса замещения KLUB-05.6d4c3c1](brake-interaction.md#klub-056d4c3c1--воспроизводимость-bi-01) — 207 проверок PASS (локально и CI); BI-01 воспроизведён на предикатах и защёлке, исправление OPEN.

- [Проект автомата подготовки РТ](rt-preparation.md) — PROTOTYPE_TESTED: 70 проверок проекта, 46 адаптера, 14 цикла, CI PASS на своих SHA. В рабочем шаге только снимки; интеграция автомата и динамическая проверка OPEN.

## История технических решений

- [Реостатное торможение и замещение — этапы, результаты и прежние задачи](history/rt.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Происхождение XML БУРТ/ВУВ и замещения](history/recovery-r5-build-equipment-config.md#неизменившиеся-xml--model-не-паспорт): точная идентичность R5 и рабочего снимка, без новой динамической проверки.
