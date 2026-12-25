# Главные резервуары и питательная магистраль
[← Пневматика](05-pneumatics.md) · [Компрессоры](aux-fans-compressors.md)
DOC-01b5a — SOURCE_REVIEWED. База 0c590eb02430382917aab8132ff9c322437ebf36. [Параметры](../../vl80s/include/vl80s.h), [инициализация](../../vl80s/src/vl80s-init-pneumo-supply.cpp), [цикл](../../vl80s/src/vl80s-step-pneumo-supply.cpp).
Ядро: [Reservoir](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/reservoir.cpp), [PressureRegulator](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/pressure-regulator.cpp), [XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/pressure-regulator.xml).
## Наглядная модель

![Схема пневмоснабжения](diagrams/pneumatics/supply-overview.svg)

![Пороги управления компрессором](charts/pneumatics/compressor-hysteresis.svg)

Это схематическое изображение порогов, а не временная осциллограмма. Точное граничное поведение `Hysteresis` ещё OPEN. [Интерактивный расчёт утечки](interactive/pneumatics.html).

## Объёмы на секцию
| Резервуар | Header default, м³ | Оба штатных XML, м³ | k утечки |
|---|---:|---:|---:|
| Главный |.9|.9|1e-6|
| Запасной |.055|.055|1e-6|
| Токоприёмника (после редуктора) |.032|**.150**|1e-6|
| Управления/ГВ (перед редуктором) |.150|**.032**|1e-6|

**MODEL — уточнение по рабочему 64060ff:** [активный XML](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/cfg/vehicles/vl80s/vl80s.xml) и [неактивный XML](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/cfg/vehicles/vl80s/vl80s-inactive.xml) переопределяют header defaults; [loadConfig](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/src/vl80s.cpp) читает значения напрямую, [initPneumoSupply](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/src/vl80s-init-pneumo-supply.cpp) конструирует соответствующие Reservoir. При штатном чтении ожидается 32 л до редуктора и 150 л после, [initBrakeDevices](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/src/vl80s-init-brake-devices.cpp) задаёт pFL до и min(.5,pFL) после. Так записано уже в R5. Реальная аппаратная схема и установленные объёмы — [отдельный справочник](../DOT_VL80_REFERENCE/10-PNEUMATIC_SUPPLY.md). Проверка runtime load NOT_RUN; это исправление описания, не правка или доказанный дефект модели.

 Reservoir: dp/dt=(Q-k*p)/V; давление MPa, согласованная размерность Q MPa*m³/s, не объём свободного воздуха. При Q=0 аналитически p=p0*exp(-k*t/V); для ГР постоянная времени 900000 с. В ODE нет явного ограничения p>=0.
## Регулятор
Min_pressure=.75, Max_pressure=.9 MPa, Order=0; Hysteresis(min,max,true), getState инвертирует состояние гистерезиса. Точные сравнения на границах проверить в Hysteresis. Команда МК = valid && master && compressor && местный тумблер 226 && regulator. Ubus предыдущего кадра. QMK=.02*max(0,.0077*omega-pGR). 
## Баланс
```mermaid
graph TD
 MK[МК] --> GR[ГР и ПМ]
 GR --> RU[Резервуар управления]
 GR --- F[Передний кран и рукав]
 GR --- B[Задний кран и рукав]
 GR --> UBT[УБТ]
 GR --> EPK[ЭПК]
 GR --> RD[Реле давления ТЦ]
 GR --> H[Свисток/тифон]
 GR --> S[Песочницы]
```
Qpm_aux=.004*max(0,pGR-pRU). На исходной базе DOC-01b5a QGR=QMK+QUBT+QEPK+QRD+Qfront+Qback-Qpm_aux. На текущем 64060ff добавлены Qhorn и Qsand (фактические знаковые getFLflow() обоих устройств). Потоки потребителей знаковые, не менять знаки повторно. RU получает тот же Qpm_aux. Краны получают поток рукавов до интегрирования ГР; после интегрирования получают новое давление и обновляются, затем рукава получают давление/коэффициент крана. Исторический R5 использовал train_coord ± dir*(length/2-shift); текущий 64060ff передаёт setVehiclePosition(profile_point_data.position,right,orth,up), задний right/orth с обратными знаками, и applyHoseControl непосредственно до step. setControl(nullptr) на кранах/рукавах исключает дублирование клавишного источника, COMMON даёт команду, не физическое состояние. Это дискретное сопряжение, не отдельная распределённая модель ПМ.
Текущая сверка [64060ff](https://github.com/alexval2014/RRS_vl80-_Cockpit/blob/64060ffc3f1180cd02525522b329ea6f6d5f441a/vl80s/src/vl80s-step-pneumo-supply.cpp): N178 от 225 или 228 → свисток; E57 225/228 → тифон; E36 228/229 → песочницы. Оба устройства рассчитываются до шага ГР. [Сравнение с R5](history/recovery-r5-control-pneumo.md#8-реально-изменившихся-исходников--что-осталось-и-что-заменено). Новые динамические проверки NOT_RUN.
## OPEN
PN-SUP-01: проверить фактический SDK, начальные давления, уставки и объёмы по документации ВЛ80С.
PN-SUP-02: проверить баланс двух секций, разрыв рукавов, знаки потоков и задержку сопряжения.
PN-SUP-03: проверить неотрицательность давления при больших dt/расходах; не скрывать диагностические значения.
PN-SUP-04: утечка модели и производительность МК требуют калибровки, динамические испытания OPEN.
