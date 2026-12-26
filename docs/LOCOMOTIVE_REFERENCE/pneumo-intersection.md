# Межсекционные пневматические соединения
[← Пневматика](05-pneumatics.md) · [СМЕ](08-sme.md)
DOC-01b5g — SOURCE_REVIEWED (локальная топология); совместимость SDK и joint OPEN.
[Инициализация](../../vl80s/src/vl80s-init-brake-devices.cpp), [ТМ](../../vl80s/src/vl80s-step-brakes-equipment.cpp), [ИМ/ТЦ](../../vl80s/src/vl80s-step-brakes-control.cpp), [ПМ](../../vl80s/src/vl80s-step-pneumo-supply.cpp).
![Четыре межсекционные линии и семь пар кранов и рукавов](diagrams/pneumatics/intersection.svg)

Показана условная пара задними торцами; передние рукава FL/BP/BC не прорисованы отдельно. Направление расхода зависит от разности давлений, состояния крана и соединения. Схема не утверждает совместимость с фактическим SDK.

## Как различать команды и состояние

На всех трёх группах используется COMMON, но их значения не взаимозаменяемы:

| Механизм | ControlID | Положение при старте | Невалидная команда |
|---|---|---|---|
| Концевые краны (Toggle) | 141–146, 188 | Уставка по isLinked каждого рукава, не физический угол | Сохранить прежнюю уставку |
| Разобщительные краны (Toggle) | 190, 191 | Из Trigger; КН8/КН20 должны совпасть, иначе явная ошибка | Сохранить прежние уставки |
| Расцепные рычаги и рукава (Switcher) | 164/165; 149–154/189 | 1 — нейтраль, независимо от положения устройства | 1 — отпускание; не повторять крайнее удержание |

Результат сверки [43e7fea](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/43e7fea058f94e78f653c0481185274867987649), [c31e987](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c31e9876869b8e97b7009c51e6c8a0cd4253b597), [00f6e08](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/00f6e080a329e24b7b9d43515006e18e9c5eab6c), [e746708](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e746708c6c199d7b7126228868e25e26783ba38b), [e82e997](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e82e99737ba133853cd3e814ce9d3543a61f79de), [e113f88](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e113f88c3d4a3b3e7a48cc2b022f37ae9d6c45ae). Слот 1 относится к секции; команда не является SignalID обратной связи. 166/167 пока не зарегистрированы, см. [вопрос RRS-UP-001](../RRS_UPSTREAM_ISSUES.md#rrs-up-001--фиксация-расцепного-рычага). Крайняя, но устаревшая валидная команда не распознаётся этим адаптером. Фактическое положение, Joint, давление и TCP проверять отдельно. Подробности: [разобщительные краны](pneumo-control.md), [рычаги](cockpit-address-map.md#m01-i03f--расцепные-рычаги-ci-pass), [история](history/hoses.md).

## Топология
FL/BP/BC имеют передний и задний рукава, IL только задний. Всего 7 пар кран/рукав на секцию. FL связан с ГР, BP с резервуаром ТМ, BC с входом разветвителя, IL с резервуаром ИМ. initBrakeDevices для каждого рукава при isLinked вызывает connect и open, иначе close. Это команды, не подтверждение фактического соединения. FL/BP начальные давления задаются явно; IL/BC здесь не инициализируются явно.
```mermaid
graph LR
 A[Секция A] --- FL[ПМ FL]
 A --- BP[ТМ BP]
 A --- BC[ТЦ BC]
 A --- IL[ИМ IL только зад]
 FL --- B[Секция B]
 BP --- B
 BC --- B
 IL --- B
```
Схема условна для пары задними торцами; не доказывает соединение IL в произвольной тройке.
## Порядок
Каждая магистраль получает getFlow рукава через setHoseFlow крана, суммирует getFlowToPipe с местными потоками, интегрирует давление, затем передаёт новое давление крану, step крана, передаёт pressureToHose и flowCoeff рукаву, step рукава. Координата train_coord ± dir*(length/2-shiftCoord), shiftSide из крана. ТМ: местные потоки ВР, УБТ, ЭПК; ИМ: ВР если разрешён, 254, КЭБ/ЭПВ1; BC: УБТ; FL: компрессор и потребители. Потоки сопряжены с задержками, порядок joint в ядре OPEN.
## Локальная IL конфигурация
[Кран](../../cfg/vehicles/vl80s/pneumo-anglecock-IL.xml): IsOpened1, SwitchTime .2, kPipe .8, kAtm .1, K_sound2.5, ShiftSide -.3 м, ShiftCoord .4 м, Order1 Euler 1. [Рукав](../../cfg/vehicles/vl80s/pneumo-hose-IL.xml): Name IL, Order0, K_sound1.5, Length .71 м.
## Сравнение с upstream RRS
[Кран](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-anglecock.cpp): при HANDLE_POS<.05 закрыт, иначе открыт; Qpipe=Qhose при открытом иначе 0; pressureToHose=p либо 0; k=min(kPipe,.5*Vpipe/dt)*HANDLE_POS либо kAtm. dpos/dt=sign(delta)/SwitchTime при abs(delta)>.05 иначе 20*delta/SwitchTime. Ограничение k в stepKeysControl.
[Рукав](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-hose.cpp): getFlow при is_linked читает вход joint, иначе -k*p. В этой ревизии геометрия RootPosition/MiddleLength/HeadLength, состояния FREE/DO_CONNECT/CONNECTED/DO_FIX/FIXED и ODE углов. В историческом снимке локальный ВЛ80С вызывал старые setCoord/setShiftSide; на снимке M01-I05.4 этот путь остался у заднего IL. XML IL использует Length и Order0, upstream loader этих полей геометрии не читает. Поэтому нельзя считать upstream реализацию точным контрактом установленного SDK RRS1.10.0. Требуется отдельная сверка версии; формула joint пока не исследована.
## OPEN
PN-SME-01: совместимость API и XML с фактическим SDK, версия joint.
PN-SME-02: проверить топологию IL в двух/трёх секциях и ориентацию; задний рукав только один.
PN-SME-03: проверить баланс потоков joint, порядок вызовов, разрыв под давлением, закрытый кран и задержки.
PN-SME-04: проверить начальные состояния IL/BC и подтверждение соединения.
Код не изменён; сборка, заводская сверка и динамические испытания OPEN.

## M01-I03b — управление концевыми кранами ТМ (CI PASS, isolated)

| ControlID | Слот | Назначение | Открыть / закрыть |
|---|---|---|---|
| 141 | COMMON = 1 | anglecock_bp_fwd | Shift+F2 / Ctrl+F2 |
| 142 | COMMON = 1 | anglecock_bp_bwd | Shift+F3 / Ctrl+F3 |

Оба профиля schema 615: `value=0` — временное начальное значение; после формирования состава [initBrakeDevices](../../vl80s/src/vl80s-init-brake-devices.cpp) задаёт и публикует независимые команды по `hose_bp_*->isLinked()`. Это **уставка**, не фактическое положение крана. Перед вычислением пневматики [applyAnglecockControls](../../vl80s/src/vl80s-step-controls.cpp) применяет конечную команду (>0.5 — открыть, иначе закрыть); невалидная или неоднозначная команда оставляет предыдущую уставку. Старый отдельный путь клавиш BP отключён; управление клавишами перенесено на штатный ToggleHandler RRS. Геометрия и физика не изменены. Ни положение крана, ни давление не подтверждаются этим регистром. Локальные фрагментные тесты PASS. [50648064536](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064536) на [43e7fea](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/43e7fea058f94e78f653c0481185274867987649) проверил маршрут и начальные комбинации с upstream Qt контейнером и двойниками исполнительных устройств; [50648064537](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064537) baseline и [50648064526](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648064526) SME — SUCCESS. Доказательство ограничено изолированным тестом; PN-SME-01–04 и runtime не закрыты.


## M01-I03c — общие концевые краны ПМ и ТЦ (CI PASS)

| ControlID | Слот | Устройство | Открыть / закрыть |
|---|---|---|---|
| 143 | COMMON = 1 | anglecock_fl_fwd | Shift+F6 / Ctrl+F6 |
| 144 | COMMON = 1 | anglecock_fl_bwd | Shift+F7 / Ctrl+F7 |
| 145 | COMMON = 1 | anglecock_bc_fwd | Shift+F10 / Ctrl+F10 |
| 146 | COMMON = 1 | anglecock_bc_bwd | Shift+F11 / Ctrl+F11 |

Schema 615: 60 CAB1, 6 COMMON (141–146). Все шесть кранов используют общий метод `applyAnglecockControls` с проверкой слота и конечности. Команда каждого крана инициализируется индивидуально по сцеплению соответствующего рукава; начальная установка выполняется в прежнем порядке ТЦ → ПМ → ТМ. Клавиши перенесены из init-файлов в native XML; старый путь клавиш отключён только для этих кранов. Отсутствующие/неоднозначные/нечисловые команды сохраняют уставку; значение 0.5 закрывает, >0.5 открывает. Рукава, IL и разобщительные краны не перенесены; геометрия, давление, поток, тормозная динамика без изменений. Локальные проверки с двойниками пройдены; CI [50648776046](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50648776046) подтверждает 12690 проверок на upstream контейнере, 64 стартовые комбинации. Полный RRS/live OPEN.

## M01-I03d — задний концевой кран ИМ (CI PASS)

| ControlID | Слот | Устройство | Открыть / закрыть |
|---|---|---|---|
| 188 | COMMON = 1 | anglecock_il_bwd | Shift+9 / Ctrl+9 |

Schema 615: 60 CAB1, 7 COMMON (141–146, 188). [Инициализация](../../vl80s/src/vl80s-init-brake-devices.cpp): существующий задний рукав ИМ подключается при `isLinked()`, кран получает ту же уставку и она публикуется как COMMON 188. Нет переднего крана и рукава ИМ; задний `hose_il_bwd` остаётся единственным IL-коннектором. Клавиши крана из [initBrakesControl](../../vl80s/src/vl80s-init-brakes-control.cpp) сохранены в обоих native XML (KEY_9, Shift/Ctrl). [applyAnglecockControls](../../vl80s/src/vl80s-step-controls.cpp) обрабатывает 188 наравне с шестью предыдущими кранами; отсутствующий, двойной или нечисловой вход не меняет уставку. [stepBrakesControl](../../vl80s/src/vl80s-step-brakes-control.cpp) отключает второй путь управления только краном ИМ. Рукав ИМ (клавиша 0), геометрия, потоки и ODE не изменены. Значение 188 — команда, не физическая обратная связь. Локальный фрагментный тест: 33173 проверки и 128 комбинаций сцепления с двойниками; CI [50649372026](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50649372026) подтвердил 33173 проверки / 128 комбинаций с upstream контейнером; baseline [50649372065](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50649372065) PASS 6/6 CTest и дополнительные проверки. Полный RRS/live OPEN.


## M01-I04 — аудит команд рукавов (исторический, до переноса)

Цель — RRS 1.10.0 BETA. По сообщению автора предоставлена сборка RRS-1.10.0-beta_05.12.2026.7z с новым ЭП1М; сторонний модуль сопряжения уже управляет локомотивом. Бинарники не исследованы, соответствие SHA не установлено. После релиза предусмотрена отдельная сверка RRS110-RELEASE-SYNC.

Эталон ЭП1М 471ff31e087970f61b6f76b828763c627ea53248, ep1m/src/ep1m-step-controls.cpp:271–274: setExternalState(round(value)) для FL/BP. Ядро 894087875ce9277236f5fa391154b148a6758da1, simulator/device/src/pneumo-hose.cpp: 0 disconnect/fix, 1 neutral, 2 unfix/connect. Не считать команды физической обратной связью. Требуется проверить обработку удержания/отпускания и конфликтов до интеграции.

| Рукав | Клавиша (Shift соединение, Ctrl разъединение) | Источник init |
|---|---|---|
| BP fwd | F1 | vl80s-init-brakes-equipment.cpp:66–73 |
| BP bwd | F4 | vl80s-init-brakes-equipment.cpp:75–81 |
| FL fwd | F5 | vl80s-init-pneumo-supply.cpp:81–88 |
| FL bwd | F8 | vl80s-init-pneumo-supply.cpp:90–96 |
| BC fwd | F9 | vl80s-init-brakes-control.cpp:78–85 |
| BC bwd | F12 | vl80s-init-brakes-control.cpp:87–93 |
| IL bwd | 0 | vl80s-init-brakes-control.cpp:53–61 |

Все семь пока используют legacy setControl в соответствующих step-функциях. План: сверить существующие ControlID и оба XML, затем перенести Switcher с нейтралью 1, сохранить топологию и порядок пневматических вычислений. Геометрический API setCoord/setShiftSide требует отдельной сверки. 166/167 FIX отложены до уточнения контракта (RRS-UP-001), 164/165 не менять. SOURCE_REVIEWED_PARTIAL; production changes/tests NOT_RUN; progress 9/63.


## M01-I04 — штатное управление семьью рукавами (CI PASS)

| ControlID | Рукав | Клавиша |
|---|---|---|
| 149 | hose_bp_fwd | Shift/Ctrl+F1 |
| 150 | hose_bp_bwd | Shift/Ctrl+F4 |
| 151 | hose_fl_fwd | Shift/Ctrl+F5 |
| 152 | hose_fl_bwd | Shift/Ctrl+F8 |
| 153 | hose_bc_fwd | Shift/Ctrl+F9 |
| 154 | hose_bc_bwd | Shift/Ctrl+F12 |
| 189 | hose_il_bwd | Shift/Ctrl+0 |

Слот COMMON=1, XML `value=1.0`, Switcher 3 положения, пружинный возврат 0/2→1; 0 — разъединить, а свободный рукав закрепить; 1 — отпускание; 2 — снять с подвеса, а свободный рукав соединить. Значение не является положением рукава или подтверждением от Joint. Схема 615, 60 CAB1, 18 COMMON. Переднего ИМ нет. Начальные физические состояния по существующей топологии неизменны, а команды стартуют в нейтрали.

[Адаптер](../../vl80s/src/vl80s-step-controls.cpp) принимает только точные 0/1/2 из COMMON без дубля CAB1, невалидные данные → 1. Перед каждым существующим шагом рукава отключён legacy Device key pointer и передана команда в `PneumoHose::setExternalState`. В [upstream](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-hose.cpp) нейтраль очищает prev_command, но не ожидающие флаги; preStep потребляет и очищает последние. Поэтому команда подаётся ровно один раз непосредственно перед шагом, не заранее из stepControls. Удержание/повторное нажатие реализуются upstream, без собственной защёлки. Потоки, геометрия, давление, связи и ODE не изменены. Устаревший корректный крайний вход сам по себе не обнаруживается; свежесть транспорта, live TCP/клавиатура, Joint и полноценная пневматика OPEN. Геометрический API setCoord/setShiftSide требует отдельной миграции.

Локальная регрессия: 5859 утверждений / 128 сочетаний начальных связей с двойниками, 20 Python проверок XML/маршрутов, существующие проверки PASS. CI на реальном контейнере пройден.

**CI PASS M01-I04:** [control access 50679362560](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362560) — 5859 hose assertions / 128 initial combinations with actual upstream container and actuator doubles; [baseline 50679362518](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362518) — 6/6 CTest; [SME 50679362583](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50679362583) — SUCCESS. Полная сборка и реальные Joint/TCP/пневматика NOT_RUN.

## M01-I05.2–I05.4 — временная геометрия BP, FL и BC

Статус на `e771adc92e34198992a7f24a13e280c3f955776f`: `SOURCE_REVIEWED`. Описание выше про старый геометрический API относится к историческому снимку и, на этой ревизии, к заднему IL. Новый API применён только к шести рукавам BP/FL/BC.

| Магистраль | Локальный XML и перенос значений ВЛ60К | Загрузка из папки машины | Пространственный шаг |
|---|---|---|---|
| ТМ (BP) | [pneumo-hose-BP.xml](../../cfg/vehicles/vl80s/pneumo-hose-BP.xml), [65d835f](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/65d835fc0ef21a3e9bafadb47adc34b210fd2e55) | [6116ae2](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/6116ae260cb29b9f7d540078b6782ad2d4756e9c) | [cf53b11](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/cf53b11a134f4d2ad240df8d7e8beeb94ff07c4e) |
| ПМ (FL) | [pneumo-hose-FL.xml](../../cfg/vehicles/vl80s/pneumo-hose-FL.xml), [8634bb2](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/8634bb2f8be8f39b6898f522da3e473778726b10) | [6c4e4e5](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/6c4e4e5cce9e65595934c68a8cdb4aab75dd5b78) | [e771adc](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/e771adc92e34198992a7f24a13e280c3f955776f) |
| ТЦ (BC) | [pneumo-hose-BC.xml](../../cfg/vehicles/vl80s/pneumo-hose-BC.xml), [2b02645](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/2b02645a7805a27ea6649c355834faa5a921b4b8) | [c0692bd](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c0692bdf3c3bfb5d9dcab4da74f091467c827b94) | [459e9dc](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/459e9dc48fd986daf38f55501071badfb74a2a6f) |

- **Координаты.** Для переднего рукава `setVehiclePosition(position, right, orth, up)`; для заднего — `setVehiclePosition(position, -right, -orth, up)`. Это передача системы координат вагона; локальные точки подвеса берутся из XML. В diff не изменены давление, коэффициент потока, порядок `applyHoseControl` → `step` и топология.
- **Временный кузов.** Размеры привязаны к ВЛ60К. Не использовать их как обмер ВЛ80С и не переносить автоматически на будущую модель. Происхождение и условие замены записаны в [f99fc0f](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/f99fc0f3d95021ffd8a12a63e2002e42e762f26e).
- **ИМ (IL).** Единственный задний рукав сохраняет `setCoord/setShiftSide` и собственный [XML](../../cfg/vehicles/vl80s/pneumo-hose-IL.xml) со старым `Length=0.71`. Геометрию IL переносить отдельно; не копировать значения BP/FL/BC без проверки.
- **Приёмка.** CI на техническом SHA не найден; прежний зелёный M01-I04 не подтверждает геометрию I05. Проверить сборку на закреплённом SDK, ориентацию переда/зада и визуальные точки, соединение/разъединение и потоки при совместной работе секций. Исходные вопросы PN-SME-01–04 не закрыты.


### M01-I05 — переход рукавов на пространственный API RRS 1.10.0

Статус: IMPLEMENTED / STATIC PARTIAL; полная сборка и динамика NOT_RUN.

Все семь рукавов используют setVehiclePosition; задние получают -right, -orth, up. BP/FL/BC загружают локальные XML. Order=6 во всех четырёх XML; LinesNum=0, обработка этого поля базовым рукавом не подтверждена. Временная геометрия TEMPORARY_VL60_GEOMETRY: BP 435+157 мм, FL 435+157 мм, BC 285+157 мм, IL 553+157 мм (сохранена суммарная длина 710 мм). Точное соответствие геометрии архиву бета-версии требует отдельной сверки. Инициализация isLinked/connect и кранов сохранена. Joint OPEN: конфигурация модуля не найдена. В vl80s-signals.cpp, vl80s-output.cpp и vl80-out-signals.h именованные сигналы рукавов не обнаружены; назначение новых OUT отложено до сверки модели и RRS-STD-04. Не менять физику ради анимации. R5 не изменён.


### M01-I05.15 — hose geometry CI checkpoint

CI VERIFIED (static contracts and isolated controls only), tested commit `cf46be248df0327bd0379de17d2c842633917c73`. Baseline run [50757778134](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778134), job 156629443682: 6/6 CTest, project contracts PASS (individual geometry test name not printed). Control access run [50757778177](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50757778177), job 156629444569: 5859 hose, 100 rod, 117 shutoff, 33173 anglecock assertions (39249 total), 273 combinations. Seven spatial calls and four local XML configs implemented. TEMPORARY_VL60_GEOMETRY remains provisional; exact beta resource comparison, Joint module compatibility, full RRS build, live dynamics and animation NOT_RUN/OPEN. No acceptance of full 02.3 implied. Next: review remaining native control migration against current branch plan; preserve parallel STD work and R5.

## История технических решений

- [Межсекционные рукава и краны I03–I05 — этапы, результаты и прежние задачи](history/hoses.md)

Исторические статусы относятся к своим SHA. Для следующего шага сверяйтесь с [CURRENT_CONTEXT](../../CURRENT_CONTEXT.md), не восстанавливайте старую очередь целиком.

[Историческое происхождение питания, тормозов и сигналов](history/pre-r5-brakes-control-origin.md) — первый IL/СА3, семь рукавов и первоначальная геометрия. Только история; текущие native COMMON и пространственные координаты см. выше.
