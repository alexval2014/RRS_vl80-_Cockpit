# Приборы безопасности

[← Содержание](README.md) · [База знаний](../KNOWLEDGE_CORE/INDEX.md)

Статус: SOURCE_REVIEWED для границы классической власти; сквозные сценарии безопасности OPEN.

## Навигация по исходникам

- [cfg/vehicles/vl80s/3SL-2M.xml](../../cfg/vehicles/vl80s/3SL-2M.xml)
- [vl80-equipment/include/vl80-safety-device.h](../../vl80-equipment/include/vl80-safety-device.h)
- [vl80-equipment/include/vl80-sl2m.h](../../vl80-equipment/include/vl80-sl2m.h)
- [vl80-equipment/src/vl80-safety-device.cpp](../../vl80-equipment/src/vl80-safety-device.cpp)
- [vl80-equipment/src/vl80-sl2m.cpp](../../vl80-equipment/src/vl80-sl2m.cpp)
- [vl80s/src/vl80s-init-safety-devices.cpp](../../vl80s/src/vl80s-init-safety-devices.cpp)
- [vl80s/src/vl80s-safety-output.cpp](../../vl80s/src/vl80s-safety-output.cpp)
- [vl80s/src/vl80s-step-safety-devices.cpp](../../vl80s/src/vl80s-step-safety-devices.cpp)

## STD-03d2 — публикации безопасности (историческая сверка)

На [527ab46](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/527ab4676c5fc18bad7ef4bffb8d62de2d93bdb5) в [аудите writers](../RRS_STD_03D_WRITER_AUDIT_RU.md) подтверждены общие getters пяти ламп legacy 62,61,64,63,60 ↔ OUT 504..508, PSS legacy 50/51 ↔ OUT 509, кнопки бдительности legacy 4/5/6 ↔ OUT 517/518/519. OUT 510/511 — наличие/положение ключа ЭПК; 512..516 — питание, свисток, аварийный контакт, два расхода, не подменять одним битом. ФР legacy 48 берётся из isReady, ТР 57 — инверсия interlock, РП 53 — OR четырёх, РЗ/РКЗ 55 — ground trip; ВУ 58/59 — БРД, не вентиляторы. Это статические публикации на SHA аудита, не динамическая проверка защит. Сопоставление полярности ламп ЭП1м и КЛУБ не завершено. См. [КЛУБ](10-klub.md).

## Карточки оборудования и алгоритмов

Заводские карты и сквозные испытания остаются OPEN. Граница действующей модели описана ниже.

[← Содержание](README.md)

## История технических решений

- [КЛУБ-У, ЭПК и СМЕ: теневой режим и транспорт — этапы, результаты и прежние задачи](history/klub.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

## Граница полномочий классической безопасности

[f06a91f](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/f06a91ffe6a507bb39fed3735a737dee787f3c11) вынес `safetyEPKPowered()` и `safetyTractionAllowed()`. На текущем исходнике первый возвращает выход УКБМ (`safety_device->getEPKstate()`), второй после [a352a05](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/a352a05647e43d176864ac7492f5fdca8df62cc6) требует `traction_cmd_valid && traction_cmd_enable && (!km->isReversHandle() || epk->isKeyOn())`. Это именно разрешение тяги через валидную СМЕ, не автоматическое разрешение по состоянию дисплея КЛУБ. Роль ведомой не подразумевает открытый в её кабине второй ключ. Отдельная логика РТ описана в [СМЕ](08-sme.md) и [замещении](brake-interaction.md). Контракт проверен по [исходнику](../../vl80s/src/vl80s-step-safety-devices.cpp) рабочего HEAD 64060ff. Интегральный тест ЭПК/КЛУБ/СМЕ не проводился.

[Историческая сверка R5: щитки и шаги управления](history/recovery-r5-control-pneumo.md): старый прямой выход ЭПК и текущий KLUB shadow сравнены по исходнику; приёмка не менялась.
