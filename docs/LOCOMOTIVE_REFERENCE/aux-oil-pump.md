# Маслонасос 4ТТ-63/10, ТРТ-121 и управление охлаждением
[← Электрические цепи](02-electrical.md) · [ФР](aux-phase-splitter.md) · [Трансформатор](electrical-transformer.md)

![Управление насосом](diagrams/auxiliary/pump-interlock.svg)

![Расход масла](charts/auxiliary/pump-flow.svg)

Обороты заданы независимо; график не решает баланс моментов. [Расчётный стенд](interactive/auxiliary.html).

DOC-01b4d2 — SOURCE_REVIEWED, база ee8e2b18f459ab557cbf681a5851dc2d292af870.
Источники: [насос](../../vl80-equipment/src/vl80-oil-pump.cpp), [XML](../../cfg/vehicles/vl80s/oil-pump-4tt-63-10.xml), [ТРТ](../../vl80-equipment/src/vl80-thermal-relay-trt.cpp), [параметры ТРТ](../../vl80-equipment/include/vl80-thermal-relay-trt.h), [управление](../../vl80-equipment/src/vl80-transformer-cooling-control.cpp), [цикл](../../vl80s/src/vl80s-step-aux-machines.cpp).

## Параметры
380 В, минимум 280, максимум 460; 1500/1410 об/мин, 2200 Вт на валу, 7.5 А, КПД .55, Rф20=1.74 Ом, alpha=.00393; Qnom=63 м³/ч, Hnom=10 м; масло -15..85°C, cold forbidden ниже -30°C. Калибровка: Istart45 А, кратность момента2, J=.12 кг·м², трение .001 Н·м·с, rho850, вязкость reference8 cSt, exponent .20, sensitivity .35, ready speed .90, ready flow .75, C=70000 Дж/К, UA120 Вт/К. Order2, SubStepNum4, Solver rk4 (реальный solver OPEN). Не независимая заводская верификация.

## Уравнения
omega=2*pi*rpm/60; sn=clamp(1-omega_nom/omega_sync,.001,.5); Mn=Pshaft/max(omega_nom,1); Mmax=lambda*Mn; skr=sn/max(lambda'-sqrt(lambda'^2-1),.001), lambda'=max(lambda,1.01).
u=clamp(U/Unom,0,1.25); s=clamp(1-omega/omega_sync,.0001,1); Mem=2*Mmax*u²/(s/skr+skr/s) при U>=Umin.
Ia_nom=(Pshaft/max(eta,.1))/(sqrt(3)*Unom); Ir_nom=sqrt(max(0,Inom²-Ia_nom²)); exponent=clamp(log(sqrt(max(1e-6,Istart²-Ir_nom²))/max(Ia_nom,.1))/log(1/sn),.2,1.5).
I=min(u*sqrt(Ir_nom²+(Ia_nom*(s/sn)^exponent)²),Istart*u) при U>=Umin, иначе 0.
Вязкость: логарифмическая интерполяция 1600 cSt при -30°C, 30 при 20°C, 8 при 50°C; за границами фиксируется. K=max(1,(max(nu,.1)/max(nu_ref,.1))^.2); F=1/(1+.35*(K-1)).
Mpump=Mn*max(0,omega/omega_nom)²*K; J*domega/dt=Mem-Mpump-.001*omega (J>=.0001). r=clamp(omega/omega_nom,0,1.25); Q=63*r*F; H=10*r²*F; Phyd=rho*g*Q/3600*H.
| T °C | nu cSt | K | Q при ном. оборотах м³/ч |
|---:|---:|---:|---:|
|-30|1600.00|2.885|37.95|
|-20|722.30|2.461|41.68|
|-10|326.08|2.099|45.50|
|0|147.20|1.790|49.35|
|10|66.45|1.527|53.19|
|20|30.00|1.303|56.97|
|30|19.31|1.193|59.02|
|40|12.43|1.092|61.03|
|50|8.00|1.000|63.00|
Powered=U>=280 && U<=1.25*460; ready=powered && r>=.90 && Q>=47.25; stalled=powered && r<.25 && I>15. 
PFnom=clamp(Pshaft/eta/(sqrt(3)*Unom*Inom),.1,.98); PF=clamp(.35+(PFnom-.35)*clamp(r,0,1),.1,.98) при powered, иначе 0. S=sqrt(3)*max(U,0)*I; P=S*PF; R=R20*max(.5,1+alpha*(Tw-20)); Pcu=3*I²*R; Pmech=max(0,Mem*omega); Ploss=max(Pcu,P-min(P,Pmech)); Qoil=120*(Tw-Toil); C*dTw/dt=Ploss-Qoil. Tw начально Toil. Потери и теплоотдача фиксируются в preStep, тепло Qoil передаётся баку трансформатора. Звук при omega>.2*omega_nom, pitch=r.

## ТРТ153/155
Оба получают одинаковый ток насоса и температуру окружающего оборудования. Номинал 9 А при 40°C, Ieff=max(.1,9*clamp(1+.0035*(40-Tambient),.7,1.3)). Кратность m=I/Ieff.
| m | Время холодного срабатывания, с |
|---:|---:|
|1.10|3600|
|1.35|1200|
|2|70|
|3|25|
|6|6|
Между точками логарифмическая интерполяция времени; ниже 1.10 — 1e9 с; выше 6 — max(1,6*(6/m)²). Нормированный нагрев L+=dt/ttrip при m>=1.10, иначе L-=dt/180; clamp 0..1.25. Trip при L>=1, самовозврат при L<=0; ручной сброс при L<=.5. manual_return_s=90 не используется непосредственно. Нагрев не температура в °C.

## Управление
```mermaid
graph TD
 A[Команда низкой температуры Э34] --> R[Реле 247]
 B[МН и питание управления] --> C[Цепь 133]
 D[129 или 130] --> C
 E[ТРТ153 и 155 замкнуты] --> C
 R -->|Запрет| C
 C --> K[133 самоподхват]
 F[Новый фронт МВ3 или МВ4] --> K
 K --> P[Питание насоса]
 K --> L[Разрешение ЛК]
 R --> L
```
247=control_power && low_oil_bus_command. Chain=control_power && MN && !247 && TRT_ok && (129||130). 133 сбрасывается при !chain, устанавливается только новым общим фронтом START3||START4. LK_interlock=133||247. Питание насоса при 133 && !fault. ТРТ обновляются после насоса, их контакты используются на следующем шаге. 129/130 представлены командами МВ, не физической готовностью. Отдельный cooling_interlock_ok=ready_MV3 && ready_MV4 && (ready_pump||247).
Температура не переключает аппараты: ниже -15 cold required; -15..20 окно перехода; выше -15 при 247 требуется переход; выше 20 при 247 overdue. Конфликт кнопок диагностируется на ведущей секции. control_state_valid=!conflict&&!cold_violation&&!overdue.
## OPEN
PUMP-01: cold forbidden и пределы масла только диагностические в изученном тракте; не вводить автоматический запрет без подтверждения схемы.
PUMP-02: powered=false выше 575 В, но ток и момент всё ещё рассчитываются с ограниченным u; согласовать семантику.
PUMP-03: LK разрешение по 133/247, не фактическому расходу; проверить потребителей отдельного cooling_interlock.
PUMP-04: ОСН учитывает номинальную VA насоса вместо рассчитанной S, пусковые токи не отражены.
PUMP-05: энергетический баланс, сходимость, тепловой поток гидравлических потерь и калибровка требуют проверки.
PUMP-06: оба ТРТ идентичны, ручной сброс и фактические выходы требуют аудита. Общий фронт START не различает вторую кнопку при удержании первой.
Сборка и динамические испытания OPEN.

[Сверка R5](history/recovery-r5-device-interfaces.md): заголовок cooling-control исторически комментирует thermal_relays_ok=true в 6.9C, **но текущий stepAuxMachines подаёт NC модельных 153/155 и обновляет их после шага насоса**. Это подтверждено чтением кода, не новый функционал и не результат runtime. 
