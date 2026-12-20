# RRS110-00.1 — исходная база

Дата: 2026-12-20. Статус STATIC_PASS (инвентаризация Git, не сборка).

- HEAD: 1e288851f82bfb21d58608d31ddd2a8acd3e0158
- Tree: 14c5b2c7087f66d6ab99eeba9bd3e2c916d34351
- Модель до плана: f024012d3113e2cc41df969e59b9904ddb4e5988; diff только четыре документа.
- RRS: 894087875ce9277236f5fa391154b148a6758da1; EP1m: 471ff31e087970f61b6f76b828763c627ea53248 — доступность коммитов подтверждена.
- R5: d8452067dab27b6220bde1d26b8ba410c28db8de; master: c7cb5dd79c20c5698832f39c9dc7077d6f996bac; archive/ra3-blok-wt32: 75c988d7e74c60972e68ee1ff262ef3e21bef423.
- Работа в существующей ветке RRS_vl80_Cockpit, без новой ветки (решение агента, пользователь может изменить).
- [CI 50619460233](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50619460233): SUCCESS на f024012d, исторический standalone SME, не новый тест.
- CMake 3.23+, C++17, Qt6 Core/Xml/Network; KLUB OFF по умолчанию, ON требует Gui/Widgets/OpenGL; installed SDK запрашивается как 1.9.4. Фактический SDK/ABI и релиз OPEN.
- Полная сборка, Qt wire и live: NOT_RUN в этом этапе. Локальные незакоммиченные изменения пользователя недоступны. KLUB/BI/RT статусы сохранены.
- Единственный AGENTS.md в дереве — корневой.

Полный инвентарь blob SHA: [RRS110_BASELINE.tsv](RRS110_BASELINE.tsv). Архив recovered исключён из модернизации.
