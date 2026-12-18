# CURRENT_CONTEXT

- Репозиторий: alexval2014/RRS_vl80-_Cockpit
- Ветка: RRS_vl80_Cockpit
- Проверенный базовый SHA: ac9c62e7cc5cd663a814fdc45cdc136416753564
- Дата: 2026-12-19

## Текущая задача
Восстановление R5 в archive/vl80s-r3-r5, затем побайтовая сверка с исходным ZIP. Предварительный учет 164/252 файлов проекта, не итог аудита. R5 не прошел полноценную сборку (исторический BLOCKED_MISSING_CMAKE). Не считать импорт приемкой.

## Следующие действия
Восстановить оставшиеся файлы, проверить весь manifest, затем сборка и испытания. Адаптация официального TCP и IOController по примеру ЭП1М — после восстановления. Существующую WT32 прошивку восстановить отдельно, не писать заново.

## Правила и источники
- AGENTS.md
- docs/KNOWLEDGE_CORE/TRANSFER_POLICY.md
- docs/KNOWLEDGE_CORE/DEFERRED_TASKS.md
- docs/KNOWLEDGE_CORE/EP1M_IOCONTROLLER_REFERENCE.md
- docs/KNOWLEDGE_CORE/WT32_COCKPIT_HISTORY.md

master не изменять до проверенного релиза; history/rrs-author-original сохраняет оригинал автора. Текущий режим Instant по распоряжению владельца; сложные задачи отложить.
