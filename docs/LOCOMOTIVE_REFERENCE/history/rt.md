# Реостатное торможение и замещение — журнал разработки

[К справочнику](../README.md) · [Тематический указатель](README.md) · [07-rheostatic.md](../07-rheostatic.md) · [08-sme.md](../08-sme.md)

> Исторические технические записи до 5274352 (22.12.2026), распределённые из двух стартовых файлов: [CURRENT_CONTEXT](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/CURRENT_CONTEXT.md), [NEXT_TASK](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/527435281828d234d024c6a6ec363eb44d2e1683/NEXT_TASK.md). Это не текущая очередь. Статусы и NEXT внутри записей относятся к моменту их создания; актуальный статус сверять по основной главе, SHA и [дереву готовности](../../RRS110_STATUS_TREE.md). Старые PASS не подтверждают runtime. Одинаковые записи объединены; различающиеся сохранены с исходным текстом.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6c partial

KLUB-05.6c partial: RT source selects only a unique connected neighbor; two connected neighbors inhibit local RT command instead of guessing physical pairing. Feedback consumption limited to selected neighbor, but sender handshake and physical pair identity remain OPEN. Single section retains local command. Full build/runtime deferred.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6c/d

KLUB-05.6c/d: rear-to-rear simulator pairing convention implemented via exchanged port flag; commands accepted only on paired rear connector; ACK and feedback only toward accepted source. ACK is not actual brake confirmation or freshness guarantee. Physical convention, stale feedback on reconnect, RT local EPK gate, build/runtime remain OPEN.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d1

KLUB-05.6d1: RT power circuit uses explicit role, rear pair and ACK on master; follower requires live rear command, no local reverser, local emergency contact clear, not local EPK key. Existing pneumatic/electrical protections retained. ACK freshness across reconnect not solved; pneumatic substitution and inactive EPK contact behavior require runtime validation. Build deferred.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d3

KLUB-05.6d3: session counter increments on observed local pair activation, echoed by follower; master gates feedback and RT on matching ACK session. Does not detect disconnect/reconnect entirely between samples, restart counter reuse or frozen transport; no runtime validation. EPK150 source audit confirms emergency contact depends on delay chamber pressure <=0.15 MPa, not key directly.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4a

KLUB-05.6d4a: preserve local RT demand without rear pair; request pneumatic substitution before brake interaction evaluation at PT or higher when pair permission absent; include RT permission in final substitution calculation. Follower command-loss latch and explicit release remain OPEN; startup ACK timing may cause substitution, runtime not tested.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4b

KLUB-05.6d4b: latch lost follower demand at PT or higher on invalid command; retain pneumatic substitution independently of electrical demand, clear only on valid zero command. No automatic release on missing frames. Runtime validation, reconnect identity and local takeover policy remain OPEN.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4c1

KLUB-05.6d4c1: clear electrical substitution request on valid zero command before early return to traction, preserving pneumatic recovery latch and emergency logic. Static source review only; startup ACK timing, actual pressure recovery and regression tests remain OPEN.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4c2a

KLUB-05.6d4c2a: updated existing C++ transport regression expected map for four added RT fields, added four explicit session transport checks. Tests authored, NOT_RUN; no compiled result claimed. Full substitution and session lifecycle tests remain OPEN.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4c2b

KLUB-05.6d4c2b: standalone GitHub Actions C++17 transport workflow added; result pending. Full RRS build deferred.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4c2c

KLUB-05.6d4c2c: GitHub Actions run 50549613015 completed SUCCESS for 96be893d8280f93e2f8cfa73ee9513b2d77452e7. Standalone transport regression PASS; full RRS and pneumatic lifecycle not verified.

<!-- Источник: CURRENT_CONTEXT.md -->
### KLUB-05.6d4c3a

KLUB-05.6d4c3a: extracted unchanged production latch transition into shared header; 12 sequential checks added to CI. Result pending; pressure dynamics and caller integration not covered.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b6a

DOC-01b6a: BURT125 XML, controller equations, shunt and integration documented; BURT-01–05 OPEN. Next DOC-01b6b: VUV60 excitation. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b6b

DOC-01b6b: VUV60 RL equations, XML, analytical checks and master/follower integration documented; VUV-01–05 OPEN. Next DOC-01b6c: brake switches. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b6c

DOC-01b6c: brake switches 49/50 state machine, timing and power ownership documented; BSW-01–05 OPEN. Next DOC-01b6d: excitation contactors. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b6d

DOC-01b6d: excitation contactors 46/47, permissions, pair feedback and brake LK chain documented; EXC-01–06 OPEN. Next DOC-01b6e: BTR-171 and shunting. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b6e

DOC-01b6e: BTR-171 resistance, energy, shunt faults and cooling documented; BTR-01–06 OPEN. Next DOC-01b6f: NB-418K6 generator mode. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-01b6f

DOC-01b6f: generator equations, signed torque, energy and 1 Mohm stiffness risk documented; GEN-01–06 OPEN. Next DOC-01b6g: full RT sequence. Documentation only.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
### DOC-02a

DOC-02a: visual reference standard, six RT SVG diagrams, four analytical SVG charts, one offline HTML with four calculation panels, links in equipment cards. Static documentation; actual RRS build/run and factory verification OPEN. Next DOC-02b: retrofit earlier electrical/traction/pneumatic cards; DOC-01b6g and KLUB-05.6d4c3c remain pending.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## KLUB-05.6d4c3c1 — characterization запроса замещения РТ

База d98cb6f7a4a4a1f26f2012fbf63617b9f7c5fd06. Предыдущий CI [50549874197](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50549874197) подтверждён по журналу: 567 SME + 12 latch PASS. В рабочем силовом шаге извлечены неизменённые предикаты pre/post в vl80-equipment/include/vl80-rt-substitution-request.h, тест tests/rt_substitution_request_behavior.cpp подключён к SME CI. GCC C++17 -Wall -Wextra -Werror -pedantic: 207 PASS (192 комбинации + 15 последовательных проверок). BI-01 воспроизведён на предикатах и latch: отсутствие ACK или задержанная передача 46/47 немедленно фиксируют замещение; позднее восстановление не снимает latch под командой. Это characterization, не исправление; новый CI pending, полная сборка/динамика DEFERRED. [Справочник](../../../docs/LOCOMOTIVE_REFERENCE/brake-interaction.md). BI-01–05 OPEN; R5/master/WT32 и классическая безопасность не изменены.

Далее **KLUB-05.6d4c3c2**: проверить CI нового коммита, разработать раздельные состояния ожидания ACK, подготовки 49/50 и 46/47, установленного РТ и действительного срыва; ограничить ожидание, обосновать время по модели, не задерживать экстренное, защиту, потерю команды или пары. До реализации составить целевые проверки. Sol Medium; High при выборе таймаута и межсекционного контракта. Полная сборка по указанию пользователя отложена.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## KLUB-05.6d4c3c2 — прототип автомата подготовки РТ

База 97e0746fe9a4777016083b3ba3a2d9b3bec2aade. CI 50616798040 (job 156185295232) подтверждён по логам: 567 SME + 12 latch + 207 characterization PASS. Добавлены vl80-equipment/include/vl80-rt-preparation.h, tests/rt_preparation_behavior.cpp и CI. Локально 70 PASS (-Wall -Wextra -Werror -pedantic, UBSan); диаграмма SVG распарсена и просмотрена после рендера Inkscape. [Контракт проекта](../../../docs/LOCOMOTIVE_REFERENCE/rt-preparation.md). Монотонные стадии ACK→49/50→46/47→ЛК→ready, каждый срок отдельно и без производственных значений; известный отказ, потеря команды/пары, emergency и потеря достигнутых разрешений обходят ожидание. Оценка ЭКГ 38×.70=26.60 с по умолчаниям, 49/50 .40 с; расписание SDK/СМЕ и реальные сроки OPEN. Рабочий силовой код НЕ изменён; 70 проверок тестируют проект, BI-01–05 остаются OPEN; новый CI pending, полная сборка и динамика DEFERRED. R5/master/WT32 не затронуты.

Далее KLUB-05.6d4c3c3: проверить CI, спроектировать и протестировать shadow-адаптер входов с текущей сессией, fresh VUP/GV, аппаратными отказами, фазами до/после расчёта и ранними return; уточнить таймеры по активному XML/SDK, P и сброс GV return, КЭБ не должен преждевременно блокировать ВР. Не передавать власть прототипу до проверки адаптера и приёмки. Sol Medium, High при неоднозначных межсекционных/пневматических условиях.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## KLUB-05.6d4c3c3a — снимки shadow-адаптера РТ

База 8a275116e3653dbbefee6bff8c19814836919b92. Предыдущий CI [50617602849](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50617602849) success (856 проверок). Добавлены vl80-equipment/include/vl80-rt-shadow-adapter.h и tests/rt_shadow_adapter_behavior.cpp, CI. В VL80s сохраняется наблюдаемая сессия, снимаются before/after на всех четырёх выходах stepRheostaticBrake. Маппинг отдельно от старой защёлки; история ACK ограничена ролью/сессией, P после PT не сбрасывает эпизод. Ведущий без пары может дать валидный 0; валидный 0 нового источника принят как диагностический сброс (проектное допущение). На стенде 46 PASS C++17 -Wall -Wextra -Werror -pedantic + UBSan. В рабочей модели только снимки, без таймеров, вызова автомата, новых OUT и изменения прежней логики. Полная сборка/динамика DEFERRED, новый CI ожидается. [Справочник](../../../docs/LOCOMOTIVE_REFERENCE/rt-preparation.md). BI-01–05 OPEN.

Далее KLUB-05.6d4c3c3b: подтвердить CI; сверить активную XML и порядок SDK/SME, допустимость auxiliary hard_fault при запуске, семантику смены источника/валидного нуля, P, GV return. Выбрать диагностические сроки с доказательствами, добавить трассу фаз до/после с одним dt и сравнение с прежней защёлкой; не изменять тормозную власть. Sol Medium; High для расписания SDK/SME. R5/master/WT32 не менять.

<!-- Источник: CURRENT_CONTEXT.md, NEXT_TASK.md -->
## KLUB-05.6d4c3c3b1 — автономный диагностический цикл

База 3b7ce253356947d3480ca5a7d3c4421570e63bf9. CI предыдущего этапа 50618914341 SUCCESS. XML: ЭКГ StepTime=.70 с, 38 механических переходов по три фазы (114 таймерных событий), номинально 26.60 с; 49/50 SwitchTime=.40 с, переход приостанавливается без обесточивания. ЛК переключаются в preStep без отдельного таймера. 27 с не являются уставкой: SDK Timer, порядок СМЕ, дискретность и обратный переход 49/50 остаются OPEN. Добавлен автономный RtShadowCycle: before с dt, after с 0, сравнение request/latch, тестовые сроки 1/4/2/1 с только на стенде. CI тест добавлен, NOT_RUN на момент записи. Рабочий силовой код не изменён. Далее проверить CI, расширить тесты переменного dt, исследовать SDK и подключить диагностический цикл к модели только с обоснованными сроками. BI-01–05 OPEN; R5/master/WT32 не менять. Sol Medium/High для SDK.
