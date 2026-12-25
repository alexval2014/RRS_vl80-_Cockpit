# Мотор-вентиляторы и компрессоры
[← Электрические цепи](02-electrical.md) · [Пневматика](05-pneumatics.md) · [ФР](aux-phase-splitter.md)
![Момент МВ](charts/auxiliary/fan-torque.svg)

![Поток МК](charts/auxiliary/compressor-flow.svg)

Кривая двигателя не включает точку s=0 (особенность исходной формулы). QFL оставлен в единицах ядра, без неподтверждённого пересчёта.

DOC-01b4d3 — SOURCE_REVIEWED. База локомотива a69a7b06fae770fda8b6c15241d26da169f803cd; исследованная ревизия RRS 894087875ce9277236f5fa391154b148a6758da1, фактический SDK сборки проверить.
Источники: [МВ XML](../../cfg/vehicles/vl80s/motor-fan-vl80s.xml), [RRS МВ](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/motor-fan-ac.cpp), [RRS МК](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/simulator/device/src/motor-compressor-ac.cpp), [МК XML](https://github.com/maisvendoo/RRS/blob/894087875ce9277236f5fa391154b148a6758da1/cfg/devices/motor-compressor-ac.xml).
## Динамика
| Параметр | МВ | МК |
|---|---:|---:|
| U_nom В |380|380|
| omega0 рад/с |157.08|157.08|
| Mmax Н·м |611.5|455.8|
| s_kr |.08|.154|
| J кг·м² |2|2|
| kf |.0154|—|
| Mxx Н·м |—|50|
| Подшаги XML |2|1|
| Solver XML |rk4|euler|
s=1-omega/omega0; Ma=2*Mmax*(U/U_nom)^2/(s/s_kr+s_kr/s); J*domega/dt=Ma-Mr. МВ: Mr=kf*omega²*sign(omega); МК: Mr=Physics::fricForce(Mxx,.1*omega). Powered=U>342; МВ ready=omega>.9*omega0 независимо от powered. Звук по питанию либо omega>=.5*omega0; pitch=omega/omega0 при включённой регулировке. preStep публикует признаки до интегрирования. МК QFL=.02*pf(.0077*omega-pFL), давление в МПа; при синхронных оборотах эквивалентное давление 1.209516 МПа. Не выдавать QFL за паспортные м³/мин без проверки единиц ядра.
## Управление
[Цикл МВ](../../vl80s/src/vl80s-step-aux-machines.cpp), [цикл МК](../../vl80s/src/vl80s-step-pneumo-supply.cpp), [инициализация](../../vl80s/src/vl80s-init-pneumo-supply.cpp).
МК: valid && master && compressor && местный тумблер 226 && регулятор давления. Питание от auxiliary_bus_voltage предыдущего кадра, иначе 0. Поток МК суммируется с потоками УБТ, ЭПК, реле давления ТЦ, рукавов и вычитается подпитка резервуара управления.
```mermaid
graph TD
 BUS[Вспомогательная шина] --> FAN[МВ1–4]
 BUS --> MK[Основной МК]
 REG[Регулятор давления] --> MK
 MK --> GR[Главный резервуар]
 BAT[Цепи управления N66] --> K135[Контактор 135]
 PVU[ПВУ7 и тумблер] --> K135
 K135 --> P11[П11М]
 P11 --> KB[КБ-1В]
 KB --> RU[Резервуар управления]
 GR --> RU
```
## КБ-1В
[Собственный Compressor](../../vl80-equipment/src/compressor.cpp). ПВУ7 контролирует резервуар управления; N134=N67*PVU7; K135 включает N66 на якорь П11М. Двигатель получает omega компрессора, компрессор — момент двигателя и противодавление. ksi=eps/(1+.5*(eps-1)*(1-cos(theta)+lambda-sqrt(lambda²-sin²(theta)))); p=pA*(ksi^gamma-1)*hs_p(omega); Q=K_flow*pf(p/MPa-p_out); J*domega/dt=ip*M-fricForce(Mxx,.1*omega); dtheta/dt=omega. Начальные omega=0, theta=pi. Подпитка из ГР=.004*pf(pGR-pRU).
## СМЕ
[updateAuxSME](../../vl80s/src/vl80s-step-aux-sme.cpp): девять полей TTL, MASTER, PHASE_START, COMPRESSOR, FAN1..4, LOW_OIL_TEMP. Локальный источник TTL=4; ведомый принимает единственный допустимый маршрут, уменьшает TTL на 1, пересылает только по разрешённому направлению. Без источника сбрасываются valid и команды. TTL — число переходов, не таймер свежести.
## OPEN
- AUX-MOTOR-01: отсутствие защиты s=0 в формуле Клосса, проверить конечность и сходимость.
- AUX-MOTOR-02: ready МВ сохраняется при выбеге; охлаждение сейчас ступенчатое, не пропорционально оборотам.
- AUX-MOTOR-03: нет токов, нагрева, пусковых нагрузок; МК не учитывает давление в моменте сопротивления.
- AUX-MOTOR-04: фактический solver, конфигурация МК и регулятора в установленном SDK, единицы потока и заводская калибровка OPEN.
- AUX-MOTOR-05: задержка питания МК на кадр и свежесть СМЕ требуют испытаний.
Программный код не изменён. Динамические испытания OPEN.

## П11М — проверка загрузки (SOURCE_REVIEWED, runtime OPEN)

Текущий P11M.xml задаёт Ra=.32, Ta/Tf=.5, cPhi_nom=.15; действующий DCMotor вместо Ra использует сумму defaults .0110+.0119=.0229 Ом, Ta/Tf/cPhi_nom не загружает, сохраняет NB-418K6 параметры L/Ce/flux. Rf30/Unom50/Inom1.67/PARALLEL читаются. [Доказательства и предложение отдельного испытания](history/recovery-r5-pantograph-origin.md#p11m--несогласованность-загрузчика-модели-не-исправление-кода) — NOT_IMPLEMENTED. Не делать вывод о фактическом давлении или исправности без запуска.

[Численная сверка магнитной кривой П11М (25.12)](history/recovery-r5-pantograph-origin.md#статический-расчёт-магнитного-потока-п11м-25122026): при 50 В вычисленная модельная cPhi≈4.74·10⁻¹² из-за нормирования по 785 А при Inom1.67. Это статическая подстановка, не измеренный момент. Подпитка из ГР и звук по напряжению могут скрывать отсутствие вращения; раздельное испытание холодного/предзаряженного пуска предложено, NOT_IMPLEMENTED, runtime NOT_RUN.
