# Межсекционные связи I06 и сопутствующие защиты — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [08-sme.md](../08-sme.md) · [15-faults.md](../15-faults.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md -->
## DOC upkeep — I05 checkpoint and fault/protection reference

Reviewed individual diffs of 11 commits through `68e5568e0dccc5dbcce66cfb37a36407de839609`; [thematic history](../../../docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md) and [XML chapter](../../../docs/LOCOMOTIVE_REFERENCE/14-config.md) now reflect rear IL spatial migration and provisional 710 mm geometry. The [fault/protection chapter](../../../docs/LOCOMOTIVE_REFERENCE/15-faults.md) distinguishes injection, latched protection and OUT diagnostics; source review only, no live or factory validation. Next documentation backfill: safety/KLUB and TCP. No production changes.


### M01-I06 — СМЕ: статическая интеграция и CI (2026-12-21)

- COMMON 192 `CTRL_SME_FWD`, 193 `CTRL_SME_BWD`: Switcher 0/1/2, нейтраль 1, самовозврат; Shift/Ctrl + Minus/Equals. Оба профиля: 60 CAB1 + 20 COMMON.
- `stepSME` отключает legacy keys, использует проверку `hoseCommand`: 0 disconnect, 2 connect, иначе без новой команды; штатный шаг и транспорт VL80SME сохранены.
- Проверенный SHA `2c4bb1da40120cab65f841266ece2f0abbdcbadf`: [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50793549678) SUCCESS, 6/6 CTest, RT shadow 14; [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50793549650) SUCCESS, 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions. Новый SME routing test статический; эти численные проверки не являются динамическими тестами СМЕ.
- Статус: STATIC_CI_VERIFIED; динамический тест команд СМЕ, полная сборка RRS, живой TCP/клавиатура и свежесть команд NOT_RUN. Следующий шаг M01-I06.11 — изолированный тест динамики команд СМЕ, затем приёмка M01. Архив R5 не изменять.


### M01-I06.16 — динамическая проверка СМЕ (2026-12-21)

SHA `295c390d872096696f3a6eb3b628b8970a92221a`: [control access](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693709) SUCCESS, 166 SME assertions / 9 command combinations; 5859 hose, 100 rod, 117 shutoff, 33173 anglecock; [baseline](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50795693969) SUCCESS, 6/6 CTest. Реальные методы VL80SME и маршрутизация извлекаются из исходников, контейнер upstream RRS, граница LegacyKeyDevice/Device подменена. Проверены удержание, нейтраль, независимость, невалидные значения, конфликт, ready, число слотов и независимое подтверждение. M01-I06 ISOLATED_CI_VERIFIED. Полная сборка, реальный Device/Joint, TCP/клавиатура и свежесть команд NOT_RUN. Следующий шаг — сверка критериев приёмки M01/02.3, без автоматического закрытия открытых проверок. R5 неизменяем.

<!-- Источник: CURRENT_CONTEXT.md -->
## DOC upkeep — SME, KM84 and native audio

Reviewed 145 individual diffs through `d8830527ec6805d8589db6b920be611e08d8e12d`; [thematic history](../../../docs/LOCOMOTIVE_REFERENCE/CHANGE_HISTORY.md), [SME](../../../docs/LOCOMOTIVE_REFERENCE/08-sme.md), [XML](../../../docs/LOCOMOTIVE_REFERENCE/14-config.md) and [sound](../../../docs/LOCOMOTIVE_REFERENCE/13-sound.md) updated. 80 Controls confirmed in each profile. M01-I06 CI scope remains isolated; source publication of sound IDs is not WAV/runtime acceptance. No production changes.
