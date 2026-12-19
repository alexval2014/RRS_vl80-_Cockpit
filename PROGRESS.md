# Ход разработки

2026-12-19 — начальная сводка из CURRENT_CONTEXT.md и AGENT_HANDOFF.md: восстановление R5 продолжается, предварительно 164/252 файлов проекта. Полная побайтовая проверка и сборка NOT_RUN. Исторический оригинал автора сохранен в history/rrs-author-original. master не изменять до приемки релиза.

История дальнейших рабочих контрольных точек добавляется с SHA, доказательствами, ограничениями и результатами тестов.


## KLUB-04.2–04.5

Optional KLUB and SpeedMap instantiated; live section inputs and shadow step wired; upstream station map path connected. Classic EPK/traction authority unchanged. Build and runtime verification deferred by user. Next: KLUB-04.6 static audit. Imported sources untouched.


## KLUB-04.6 — PARTIAL STATIC REVIEW

Reviewed CMake conditional target, initialization and shadow input/step order. Classic EPK remains authoritative. Traction code has an EPK key interlock; audit complete traction and active-cab contract before changing authority. Build/runtime deferred. Ownership, topology orientation and train length remain open. No control authority granted.


## KLUB-05.1

Centralized classic EPK coil and LK traction key interlock via safetyEPKPowered and safetyTractionAllowed. No semantic change or KLUB authority. Build/runtime deferred. Active cab and SME remain open.


## KLUB-05.2

Added Settings/SafetyEquipment to active and inactive vehicle configs and parser. CLASSIC default; KLUB-U request stored but not authoritative, explicit warnings for shadow/unavailable/unknown. Build/runtime deferred.
