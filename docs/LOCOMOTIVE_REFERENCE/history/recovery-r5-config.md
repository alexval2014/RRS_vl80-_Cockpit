# R5 — XML, конфигурации тепловых узлов, пневматики и адаптера пульта

[История](../CHANGE_HISTORY.md) · [Конфигурация](../14-config.md) · [Тяга](../04-traction.md) · [Пневматика](../05-pneumatics.md)

## Доказательства восстановления

[Диапазон](https://github.com/alexval2014/RRS_vl80-_Cockpit/compare/6f6c707b396e030760bb4672261b1494445a01da...b79d1f5a84320c234b574f769bcef77edacdc68a) +30/−0, 30 новых путей, +1135/−0. 29/29 индивидуальных patch полностью воспроизведены с учётом маркеров отсутствующего финального LF; один пустой файл без patch подтверждён blob пустого файла (0 байт). Все 30 одношаговых compare: 1 added path каждый, счётчик добавлений из patch совпал. Архив [3fd9946](https://github.com/alexval2014/RRS_vl80-_Cockpit/tree/3fd994637f3cdc89d1a61c10c7f81eb0bbfd0350) и [FILE_REGISTER](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/docs/KNOWLEDGE_CORE/FILE_REGISTER.tsv) соответствуют 20/30 точным blob; остальные 10 shield XML на момент добавления не имели последнего LF, позже добавленного в архив; 10/10 подтверждены чтением: старый текст + ровно один LF = архив. Канонический [0b95a6b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/0b95a6b90cb94826afc4a2aa78415a3bf621b1fa) совпадает с архивными 28/28 project-файлами (18 точных к раннему добавлению, 10 финальных LF). В текущем 64060ff 25/28 project blob совпадают с ранним добавлением, 3 изменены. README в корне исторического архива содержал только RRS; это не актуальная навигация. Нулевой native_test_compile.txt **не доказывает компиляцию**; статусы исторических тестов — [R1–R4](recovery-r1-r4.md), новые тесты NOT_RUN.

| Добавление | Путь (project относительный) | Байт | Blob SHA1 раннего файла | Архив | Текущий |
|---|---|---:|---|---|---|
| [ea8a6b2](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ea8a6b2bf2c272b1fd2eb374de128d4193660ac1) | recovered/R5/history/R4/logs/native_test_compile.txt | 0 | `e69de29bb2d1d6434b8b29ae775ad8c2e48c5391` | точно | не корневой проект |
| [d778156](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/d778156a352799e79f5df2778de41375a5bc7a8b) | cfg/vehicles/vl80s/thermal-BTR-171.xml | 1325 | `bb4fbe34d99b5f2ddf2702d45dbd674c1700ff1d` | точно | точно |
| [100b54e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/100b54ea50bb7fb6a5c429543a7969d331d4bb4c) | cfg/vehicles/vl80s/thermal-PRA-48.xml | 853 | `676c65b3aea630b6a632e63d5848f310c14f54ac` | точно | точно |
| [c9e4a93](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c9e4a93b99459fb042bba9e108f634140c8313ac) | cfg/vehicles/vl80s/thermal-RS-53.xml | 1009 | `d69e3ebc7525777447d193f2d7da11f9675ec698` | точно | точно |
| [b6abf18](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b6abf182453b87707e0e29711c24a5e7a5cc392b) | cfg/vehicles/vl80s/thermal-VUK-4000T-02.xml | 1018 | `b7c5757fd409f52386af5d3e0099b0d5ff748946` | точно | точно |
| [9c8053e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/9c8053edc40932f442fc7a421109eaa41e1cb13d) | cfg/vehicles/vl80s/fault-model-vl80s.xml | 1476 | `ea76e704a8907dc98e1dd6125977499cb5382810` | точно | точно |
| [b7a6419](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b7a641963c500c219dfbc265859c4dec8619e7e5) | cfg/vehicles/vl80s/mode-switch.xml | 745 | `ce186e2ff6fc57041a6c443bced347a91f063192` | точно | точно |
| [52a2f8a](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/52a2f8a923644bbcb5e22f3151d19fffc3b75e1f) | cfg/vehicles/vl80s/panel-1.xml | 152 | `215a635c8dbc9924547d268b2e604add522b8efe` | точно | точно |
| [cfc71fe](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/cfc71fece09e32b424d969bfc4fc79e6627ba487) | README.md | 4 | `6936a9bd46e3c82a3f9bcce8b884ea11d82762ac` | точно | не корневой проект |
| [d80e18e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/d80e18e81b505c0d6985d16155afbe171fc0d041) | cfg/vehicles/vl80s/pneumo-electro-valve-atm.xml | 1344 | `e85394d09f725f9eb93b74a9a048d4f9585710ef` | точно | точно |
| [1602251](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/160225152b505a7ac30137c307186551452acd74) | cfg/vehicles/vl80s/pneumo-electro-valve.xml | 1344 | `e616d4fe53ad680c43f4f91f2fcacf63acb11220` | точно | точно |
| [6baf3e6](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/6baf3e657fde04499e158626d7fe3aabe34f7153) | cfg/vehicles/vl80s/pneumo-hose-IL.xml | 351 | `715ab47104f8b74dc8ca97a8b46077a759718752` | точно | изменён |
| [eef0283](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/eef0283a94ec50da661d638d74eb1c9c16c2e3af) | cfg/vehicles/vl80s/pneumo-anglecock-IL.xml | 1277 | `7aad6d19b24bfce28897ef6d0c80fce21a6d13c6` | точно | точно |
| [ee77266](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ee77266b0e371ba428929ab5c064822eff2ba1dc) | cfg/vehicles/vl80s/pneumo-shutoff-valve-atm.xml | 881 | `7da7dac5fd5230efc042214262e44d5ab9016788` | точно | точно |
| [61ca7ef](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/61ca7ef6ecf59d0c30e44a9f8ef04ca9ae602346) | cfg/vehicles/vl80s/pneumo-shutoff-valve.xml | 881 | `b68ecd54f32f4ba85431e6b5a459f32f6048efdc` | точно | точно |
| [6f7f39d](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/6f7f39de12e8172e807f2ed6dd492e4279baf9c7) | cfg/vehicles/vl80s/shield-210.xml | 978 | `072f4cb1e6b30b26c515d9c9a539bc865115d290` | LF позже | точно |
| [c5b7dc6](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/c5b7dc69d51c8bcb67021f93a2f7ef3858ccbd25) | cfg/vehicles/vl80s/shield-215.xml | 1542 | `efc3db148635ea6a8563b82254ff60e24a93adcc` | LF позже | точно |
| [7951bf4](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/7951bf4467024c13023590ec7d6934e848f2e405) | cfg/vehicles/vl80s/shield-216.xml | 574 | `974476c1675cd4f61a460488194d0526a7b31bd0` | LF позже | точно |
| [497830b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/497830b16ac287145adb91cfd81d1c509792f3d9) | cfg/vehicles/vl80s/shield-223.xml | 991 | `4c378f73c5a6aa045552b5202889d569fd32cce8` | LF позже | точно |
| [5ffe848](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/5ffe848f071fb4d1797ef72188b2f9c730a89c20) | cfg/vehicles/vl80s/shield-224.xml | 1067 | `c34c6f9e83ca79965677dfcda551fd96e256274f` | LF позже | точно |
| [f71f14e](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/f71f14e3cab4f248cd98d859a9b3821d96f3634f) | cfg/vehicles/vl80s/shield-225.xml | 1869 | `351597dd26b20e6d19b7060e1be83c2f3a7039f3` | LF позже | точно |
| [50504d6](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/50504d64cb206cd0d635d75ac43107f5e91e8e11) | cfg/vehicles/vl80s/shield-226.xml | 371 | `18a0be77015988317a860c70f51fa681b7c71d15` | LF позже | точно |
| [9dd19d5](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/9dd19d5c227cace941572eba3a001ec5653d24ce) | cfg/vehicles/vl80s/shield-227.xml | 860 | `9fec02458fdf359be46ac086324132ea0b4c1b46` | LF позже | точно |
| [d29b555](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/d29b55576fb786d8d450f5d39cd3861225b4ee45) | cfg/vehicles/vl80s/shield-228.xml | 341 | `c8b910865cd9a03d2cfaac8be52aed8bcac59b63` | LF позже | точно |
| [451a6d4](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/451a6d470d31070545f7122751c0d6269c4d620f) | cfg/vehicles/vl80s/shield-229.xml | 151 | `2d4f9d165834011dfb0f15fd5d6b3914be7cf1b4` | LF позже | точно |
| [b3a861d](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b3a861dc3db89d966db535e4e52dd6daf567c469) | cfg/vehicles/vl80s/power-units.xml | 246 | `2499a3fe1290602bb4696753369feea0b6d619fa` | точно | точно |
| [ff36de1](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/ff36de135a8a47007e0a665f0a1de885f74b2c58) | cfg/vehicles/vl80s/trac-transformer-vl80s.xml | 7618 | `be1fd863ef41340b96f36260975c5810b034ece4` | точно | точно |
| [53bf08c](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/53bf08c69575f07e9f072f126fd1b3d327072e50) | cfg/vehicles/vl80s/vl80s-inactive.xml | 5158 | `42d3b02f67106fdfe05e2792bc89c5bd8c065c1b` | точно | изменён |
| [0afc29b](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/0afc29b03cbc76db2f8029348f303c66e9a1fb7a) | cfg/vehicles/vl80s/vl80s.xml | 5149 | `682b173a2812badfb3151249fb2f8e40ff2b5f15` | точно | изменён |
| [b79d1f5](https://github.com/alexval2014/RRS_vl80-_Cockpit/commit/b79d1f5a84320c234b574f769bcef77edacdc68a) | vl80-iocontroller/include/vl80-iocontroller.h | 730 | `d606d9c80b821e9a05747d554e939ea11135768d` | точно | точно |

## Конфиги аппаратуры (MODEL)

Четыре thermal XML совпадают с рабочим HEAD; уже описанные thermal-node алгоритмы не переисследованы. Числа ниже — **настройки программной модели**, не утверждение заводских температурных реле. См. [тепловые модели аппаратов](../traction-thermal-apparatus.md).

| Узел | C, Дж/К | U natural/forced, Вт/К | Расход, м³/мин | Warning/critical/reset °C | CoolingRequiredLoss W |
|---|---:|---:|---:|---:|---:|
| BTR-171 |112000|70/2200|206|350/500/250|10000|
| PRA-48 |250000|75/0|0|130/160/110|0|
| RS-53 |360000|40/400|50|120/150/100|5000|
| VUK-4000T-02 |180000|30/650|340|120/140/100|5000|

Все Initial/Ambient 20°C. BTR outlet rise limit 175°C, absolute 210°C; VUK rise limit 10°C. Воздух плотность 1.20 и Cp 1005 в трёх принудительно охлаждаемых моделях. Номинальные расходы в XML отмечены как технические источники, тепловые C/U и thresholds — calibration. Сверка реального оборудования отдельно; нет новой приёмки. Неизменившийся transformer XML содержит паспортные/ремонтные поля и MODEL/CALIBRATION отдельно: 25кВ/4485кВА/179.4А, тяговые 1218/638/145В, 1750/1840А, СН 406В/550/1000А, масло 1300кг/63м³/ч, воздух330, ограничения 85/95°C. Коэффициенты мощности .90/.79, thermal substep .50s, доли масла .65/.20/.15 = 1 — модельные. Никакого повторного расчёта или физического испытания.

Fault-model XML идентичен: 204=2.5s, функциональная инъекция BRD=700A, Aux113=3700A, RMT=300A (пороги 500/3500/250A, не паспортные токи повреждения), 4 startup fault words 0. Не означает внедрение позднего РТ-255 взамен БРД. См. [защиты](../15-faults.md).

Mode-switch: Order2/SubStepNum1/Euler, Vc .01,Kc .01,Pmin .35,Pnom .5,MotionTime1.0; наличие параметров не доказывает применение (ModeSwitch ещё модель-заготовка по исходникам). Panel1 S126=1, power-units S19/S20=1. Щитки 210–229: десять совпадающих с нынешними blob, исторически различие только LF; не считать номера внутри XML ID пульта. IOController header — viewer adapter, CAB1=0/CABS_NUM=1, четыре ControlHandler, init/step/processKeyboardInput/keepKM84UiConsistent; файл идентичен нынешнему, не TCP сервер и не аппаратный протокол.

## Пневматические различия и текущая конфигурация

- Обе версии electro-valve XML: Order2, Euler, U_nom50/R170/T.1, level_off/on .6/.7, Vc .001; atm Katm .1/Ksound 2.5, обычный 0/0. Обе shutoff XML: Order1, Euler, IsOpened1, Vc .001; те же отличия Katm/Ksound. XML записи не доказывают, что SDK принимает имена Vc/U_nom/Katm; см. [control air](../pneumo-control.md), где разрешение конфигурации и фактические runtime параметры OPEN.
- IL hose старый Order0/Length .71/K_sound1.5 → текущий Order6, LinesNum0, RootPosition (-.3,10.18,.66), HeadLength .157+MiddleLength .553=.710, K_sound1.5. Текущая геометрия TEMPORARY_VL60_GEOMETRY, не измерения ВЛ80С. [Исходный XML](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/cfg/vehicles/vl80s/pneumo-hose-IL.xml). Не считать геометрию проверенной; динамика рукавов OPEN.
- Активный/неактивный vl80s XML: сравнение полностью прочитанного текста показало единственные добавленные строки SafetyEquipment=CLASSIC и пояснение KLUB-U experimental shadow. Схема615/геометрия/ВЛ60 sound/масса и все объёмы сохранены. **Оба XML уже в R5 содержали PantReservoirVolume=.150 и SwitchReservoirVolume=.032, противоположно header defaults .032/.150.** На рабочем снимке `loadConfig` читает их напрямую, initPneumoSupply конструирует оба Reservoir и stepPneumoSupply подключает switch к ГР/КБ, pant через редуктор и shutoff. Инициализация switch=pFL, pant=min(.5,pFL). Следовательно ожидаемая конфигурация при штатной загрузке — **32 л перед редуктором и 150 л после него**, не 150/32. Это исправление описания, не новая модель и не доказательство неисправности. Реальный аппарат и различия выпусков см. [реальный справочник](../../DOT_VL80_REFERENCE/10-PNEUMATIC_SUPPLY.md); runtime load OPEN. [Модельные объёмы и баланс](../pneumo-supply.md), [цепи](../pneumo-control.md). 

Следующий исторический остаток `6f6c707b396e030760bb4672261b1494445a01da` включительно. Рабочий HEAD 64060ffc3f1180cd02525522b329ea6f6d5f441a, техническая точка 29d9c0b и 9/63 без изменений. Только Markdown.
