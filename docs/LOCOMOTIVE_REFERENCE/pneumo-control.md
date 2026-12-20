# Пневматические цепи управления
[← Пневматика](05-pneumatics.md) · [ПМ](pneumo-supply.md) · [Токоприёмник](electrical-pantograph.md)
DOC-01b5b — SOURCE_REVIEWED (локальная схема, редуктор и вентили RRS); база 7e5292c3038d7ac94759fd97dc8c6626f3968b84.
[Инициализация](../../vl80s/src/vl80s-init-pneumo-supply.cpp), [цикл](../../vl80s/src/vl80s-step-pneumo-supply.cpp).
![Пневматический тракт и электрические команды ВЗ, КЭП6 и К135](diagrams/pneumatics/control-air.svg)

Схема выделяет подачу воздуха, измерение давления и электрические команды. Уставки указаны в МПа. Вход КЭП6 по СМЕ относится к заднему порту; подробная формула ниже.

## ПВУ
| XML | p_min МПа | p_max МПа | IsNormalOFF |
|---|---:|---:|---:|
| [PVU1](../../cfg/vehicles/vl80s/PVU1.xml) |.27|.45|1|
| [PVU7](../../cfg/vehicles/vl80s/PVU7.xml) |.40|.70|0|
ПВУ7 измеряет давление объединённого резервуара управления/ГВ. N134=N67*statePVU7; K135 получает N134, двигатель П11М получает N66*contact135. ПВУ1 измеряет давление после ВЗ, его состояние участвует в цепи панели 1. Точные сравнения и начальное состояние базового ПВУ ещё OPEN.
```mermaid
graph TD
 GR[ГР] --> RU[РУ и ГВ 150 л]
 KB[КБ-1В] --> RU
 RU --> RED[Редуктор]
 RED --> SH[Разобщительный кран]
 SH --- RP[Резервуар 32 л]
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
