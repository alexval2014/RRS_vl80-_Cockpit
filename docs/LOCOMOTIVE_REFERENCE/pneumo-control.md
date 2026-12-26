# Пневматические цепи управления
[← Пневматика](05-pneumatics.md) · [ПМ](pneumo-supply.md) · [Токоприёмник](electrical-pantograph.md)
DOC-01b5b — SOURCE_REVIEWED (локальная схема, редуктор и вентили RRS); база 7e5292c3038d7ac94759fd97dc8c6626f3968b84.
[Инициализация](../../vl80s/src/vl80s-init-pneumo-supply.cpp), [цикл](../../vl80s/src/vl80s-step-pneumo-supply.cpp).
[Историческая SVG-схема цепей ВЗ, КЭП6 и К135](diagrams/pneumatics/control-air.svg) — объёмы на ней подписаны по header defaults, **не по штатным XML**. Для действующей конфигурации использовать Mermaid ниже.

Схема выделяет подачу воздуха, измерение давления и электрические команды. **MODEL:** штатные активный и неактивный XML на 64060ff задают SwitchReservoirVolume .032 (до редуктора), PantReservoirVolume .150 (после редуктора); заголовок имеет обратные defaults. Загрузка и порядок расчёта сверены по C++; runtime NOT_RUN. [Обоснование и источники](pneumo-supply.md#объёмы-на-секцию). Уставки указаны в МПа. Вход КЭП6 по СМЕ относится к заднему порту; подробная формула ниже.

## ПВУ
| XML | p_min МПа | p_max МПа | IsNormalOFF |
|---|---:|---:|---:|
| [PVU1](../../cfg/vehicles/vl80s/PVU1.xml) |.27|.45|1|
| [PVU7](../../cfg/vehicles/vl80s/PVU7.xml) |.40|.70|0|
ПВУ7 измеряет давление объединённого резервуара управления/ГВ. N134=N67*statePVU7; K135 получает N134, двигатель П11М получает N66*contact135. ПВУ1 измеряет давление после ВЗ, его состояние участвует в цепи панели 1. Сверка 25.12 по классу и upstream Hysteresis: p<=min reset, p>=max set, внутри диапазона hold; PVU1 direct, PVU7 inverse. После preStep ПВУ1: <=.27 выключено, >=.45 включено; ПВУ7: <=.40 включено, >=.70 выключено. До первого preStep оба имеют false, load_config state не обновляет. [Статическая сверка источников](history/recovery-r5-pantograph-origin.md#что-сохранено-в-текущем-коде); runtime/заводские уставки OPEN.
```mermaid
graph TD
 GR[ГР] --> RU[РУ и ГВ 32 л]
 KB[КБ-1В] --> RU
 RU --> RED[Редуктор]
 RED --> SH[Разобщительный кран]
 SH --- RP[Резервуар 150 л]
 RED --> VZ[ВЗ-104]
 VZ --> PVU[ПВУ1]
 VZ --> KEP[КЭП6]
 KEP --> P[Токоприёмник]
 RU --> PVU7[ПВУ7]
 PVU7 --> K135[К135]
 K135 --> KB
```
## Редуктор
[RRS source](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-reducer.cpp), [XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/pneumo-reducer.xml).
V0=.001 м³, pREF=.5 МПа, kv=100, Kflow=.01. v=clamp(kv*(pREF-pout),0,Kflow); Qin=-v*(pin-pout); dpout/dt=(Qout-Qin)/V0. Нет явного атмосферного сброса или обратного клапана: Qin может стать положительным при pin<pout. RU получает Qin предыдущего шага. Qout=sum потоков крана и ВЗ.
## Разобщительный кран
[Класс](../../vl80-equipment/src/pneumo-shutoff-valve.cpp), [XML](../../cfg/vehicles/vl80s/pneumo-shutoff-valve.xml).
Открыт при init, Shift+Backslash открывает, Ctrl+Backslash закрывает. Открыт: pdevice=ppipe, Qpipe=Qdevice; закрыт: Qpipe=0, dpdevice/dt=(Qdevice-Katm*pdevice)/V0. Katm=0, Ksound=0. Qreservoir=.004*(pdevice-preservoir), Qdevice=-Qreservoir. Поток двунаправленный, вычисляется до обновления крана. XML Vc=.001, загрузчик читает V0 и только >.001: параметр Vc не применяется.
## ВЗ и КЭП6
[RRS source](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pneumo-electro-valve.cpp), [базовый XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/pneumo-electro-valve-atm.xml).
Оба читают pneumo-electro-valve-atm с custom_cfg_dir; фактическое разрешение пути SDK проверить. Базовый XML Mode=1, Unom=50 В, R=170 Ом, T=.1 с, level_off=.6, level_on=.7, Katm_device=.1, Katm_pipe=0, Ksound=2.5. Ioff=.17647 А, Ion=.20588 А; dI/dt=(abs(U)/R-I)/T. Гистерезис обновляется в preStep. При открытом вентиле Qpipe=Qdevice, pdevice=ppipe; при закрытом Qpipe=-Katm_pipe*ppipe, dpdevice/dt=(Qdevice-Katm_device*pdevice)/V0. XML Vc не совпадает с читаемым V0.
ВЗ питается N44 блока питания, КЭП6=max(N125 панели9, SME_E16_IN заднего порта). ВЗ получает поток КЭП6 предыдущего шага, КЭП6 получает поток привода токоприёмника. Порядок: ПВУ7→К135→П11М→КБ→РУ→редуктор→кран→РП→ВЗ→КЭП6→ПВУ1. Прямой расход привода ГВ из РУ в этом балансе не представлен.
## OPEN
PN-CTRL-01: проверить класс ПВУ и точные уставки/начальные состояния по заводским данным.
PN-CTRL-02: Vc/V0 несовпадение в XML крана и базового вентиля.
PN-CTRL-03: обратный поток редуктора и устойчивость малых объёмов при Euler.
PN-CTRL-04: проверить потребление воздуха ГВ и межсекционную команду КЭП6, последовательность блокировок.
PN-CTRL-05: проверить разрешение конфигураций SDK и фактические параметры вентилей.
Сборка и динамические испытания OPEN. Код не изменён.


## M01-I03e.4 — native разобщительные краны (CI PASS)

| ControlID | COMMON | Исполнительный аппарат | Открыть / закрыть |
|---|---|---|---|
| 190 | 1 | shutoff_pant, резервуар токоприёмника | Shift+Backslash / Ctrl+Backslash |
| 191 | 1 | shutoff_ad_bp (КН8, ТМ–ВР) и shutoff_ad_il (КН20, ВР–ИМ) | Shift+Period / Ctrl+Period |

Schema 615, 60 CAB1, 9 COMMON. 0 — закрыт, 1 — открыт. XML value=0 — только заглушка; [initNativeControlInputs](../../vl80s/src/vl80s-step-controls.cpp) вызывает initShutoffControls после создания и настройки аппаратов. Публикация из isOpened() (Trigger уставки), не из XML IO. Кран 190 штатно открыт; КН8/КН20 активной секции 0/0, неактивной 1/1 согласно существующим Settings. При различии состояний запуск native прекращается с явной диагностикой обоих положений, ни один кран не изменяется. applyShutoffControls принимает только конечное значение в COMMON без дубля в CAB1; >0.5 открывает, иначе закрывает, ошибка сохраняет положения. Один ID 191 командует обоим аппаратам одновременно в одном шаге. Старый клавишный путь отключён только для этих трёх кранов; сохранены формулы, потоки, порядок расчётов, топология и настройки оборудования. Это команда, а не новый SignalID обратной связи. Локальные извлечённые тесты PASS. CI [50654640102](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640102) подтвердил 117 проверок / 8 стартовых комбинаций с upstream контейнером и 33173 проверки прежних кранов; [baseline 50654640103](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640103) PASS 6/6 CTest, [SME 50654640113](https://github.com/alexval2014/RRS_vl80-_Cockpit/actions/runs/50654640113) PASS. Полный RRS/TCP и динамика OPEN.

[П11М: выявленное несовпадение XML и действующего DCMotor](history/recovery-r5-pantograph-origin.md#p11m--несогласованность-загрузчика-модели-не-исправление-кода). Предложение тестирования, не внедрённое изменение.

[История формирования цепей ТП](history/pre-r5-pantograph-sme.md#последовательность): раздельные объёмы РУ/РП, знаки потоков и переход к БСА/S126. Старый S20 loader уже исправлен; не считать исходный исторический код актуальным.

[История РУ и ПВУ7](history/pre-r5-aux-compressor.md#model-текущие-цепи-и-наследие): ранний РУ32 л, затем splitter РП150/ГВ32 л, позднее редуктор; не использовать splitter как описание текущей топологии. Начальный К135 после компрессора, теперь перед; runtime NOT_RUN.

[Историческое введение КН8/КН20](history/pre-r5-shields-dc-brake.md#кн8кн20--рождение-пневматической-развязки): исходная двухсостоянийная модель с Period и современный COMMON191 различены, active 0/0, inactive1/1 сохранились. Сейчас загружается именно pneumo-shutoff-valve-atm, Katm=.1/Ksound2.5, обычный кран без атмосферы. PN-CTRL-02 остаётся OPEN.
