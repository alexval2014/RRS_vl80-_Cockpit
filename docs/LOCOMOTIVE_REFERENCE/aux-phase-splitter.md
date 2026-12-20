# Вспомогательная сеть и фазорасщепитель НБ-455А
[← Электрические цепи](02-electrical.md) · [Тяга](04-traction.md)

![Шина ОСН](diagrams/auxiliary/power-bus.svg)

![Момент ФР](charts/auxiliary/phase-splitter.svg)

Кривые при заданном напряжении и включённом самоподхвате. [Расчётный стенд](interactive/auxiliary.html).

DOC-01b4d1 — SOURCE_REVIEWED, база ce966bd313d25c8e5e42c8ef3e8008625a7c7f14.
Источники: [инициализация](../../vl80s/src/vl80s-init-aux-machines.cpp), [цикл](../../vl80s/src/vl80s-step-aux-machines.cpp), [ФР](../../vl80-equipment/src/vl80-phase-splitter.cpp), [XML](../../cfg/vehicles/vl80s/phase-splitter-vl80s.xml).

## ФР
XML: Order=1, SubStepNum=4, Solver=rk4 (фактический solver ядра проверить), Mmax=48.96 Н·м, s_kr=.022, U_nom=380 В, omega0=157.08 рад/с, Mxx=1.5 Н·м, J=.02 кг·м², omega_ready=141.4 рад/с, k_eds=2.389, U_min_start=280 В. Параметры донорской модели RRS VL60, не заводская верификация.
Самоподхват сбрасывается при !aux_enabled, !normal_mode или U_supply<280; иначе start_command устанавливает latch. U_power=latch?U_supply:0; powered=U_power>=280; ready=powered && omega>=141.4. Ugen=max(0,k_eds*omega), при U_supply>0 ограничено 1.10*U_supply.
s=1-omega/omega0, при abs(s)<1e-4 заменить знаковым 1e-4. Mpeak=Mmax*(U_power/U_nom)^2; Ma=2*Mpeak/(s/s_kr+s_kr/s), при малом знаменателе или Mpeak<=0 Ma=0. J*domega/dt=Ma-Physics::fricForce(Mxx,omega). Звук при omega>.35*omega0, pitch=clamp(omega/omega0,0,1.2). Выходы вычисляются в preStep до интегрирования.
## Шина
```mermaid
graph TD
 OSN[ОСН] --> FR[Фазорасщепитель]
 OSN --> BY[Без ФР]
 FR --> BUS[Шина вспомогательных машин]
 BY --> BUS
 BUS --> FAN[МВ1–МВ4]
 BUS --> MK[МК]
 BUS --> MN[МН]
```
Щиток 227: bypass имеет приоритет; normal=!bypass && TUMBLER_PHASE_SPLITTER. При aux_cmd_valid && aux_cmd_master: normal && ready => Ubus=min(Uosn,Ugen); bypass => Ubus=Uosn; иначе 0. Отказ ФР обнуляет его питание, не ОСН.
## Пуск МВ
Местные разрешения МВ1/3 от 227, МВ2/4 от 226. При отсутствии valid/master все latch сбрасываются; иначе запрет местного тумблера сбрасывает соответствующий latch, импульс START устанавливает. fan_command=valid && master && local_enable && latch. Напряжение двигателя Ubus только при fan_command && !fanFailed. Отказ/потеря Ubus сами по себе не сбрасывают latch. ACMotorFan — класс ядра, его внутренняя динамика ещё OPEN. 
## Эквивалент ОСН
S_AE92=sqrt(3)*380*90=59236.14 ВА; коэффициент .70 (калибровка). N — число powered МВ плюс МК при compressor_command && Ubus>300. S=N*S_AE92*.70 + (pumpPowered?sqrt(3)*380*7.5:0); при normal && FRpowered S*=1.04. Iosn=clamp(Uosn>100?S/Uosn:0,0,1000). Передача трансформатору на следующий шаг. При пяти машинах и насосе, ФР включён, S≈220.8 кВА. Это агрегатная оценка, не токи отдельных двигателей.
## OPEN
- AUX-01: отсутствует электрическая несимметрия и зависимость момента ФР от нагрузки генерируемой фазы.
- AUX-02: проверить параметры и динамику ФР по первичным данным, solver и фазу публикации.
- AUX-03: МВ могут автоматически восстановить питание после провала Ubus при сохранённом latch; проверить реальную схему самоподхвата.
- AUX-04: оценка ОСН не учитывает пусковые токи, действительный cos phi, отказ МК и фактическую нагрузку каждого двигателя.
- AUX-05: внутренние модели ACMotorFan/ACMotorCompressor и 4ТТ, реле 153/155 и 133/247 исследуются отдельно.
Сборка, динамические испытания OPEN.
