# Переходный и сглаживающий реакторы

[Электрические цепи](02-electrical.md) · [Оглавление](README.md)

![Циркулирующий ток ПРА](charts/electrical/pra-circulation.svg)

![Индуктивность РС](charts/electrical/reactor-inductance.svg)

Кривые отражают текущие формулы модели, а не измеренные характеристики.

SOURCE_REVIEWED, база 5332735f86a25c9765c2f9fd558b5fc218d51f20. Значения ниже — defaults заголовков, не подтверждённые эффективные XML или паспортные параметры.

## Переходный реактор

[CPP](../../vl80-equipment/src/vl80-transition-reactor.cpp) · [H](../../vl80-equipment/include/vl80-transition-reactor.h).

Режимы BYPASSED, CURRENT_DIVIDER, VOLTAGE_DIVIDER, COMMUTATION. Только последние два рассчитывают Icir=min(Ilimit,abs(Usection)/X) при X>1e-9. R=max(1e-9,Rref*(1+alpha*(T−Tref))). Udrop=R*abs(Iload); P=R*(Iload²+Icir²). Defaults X=0.12 Ом, Rref=0.0018 Ом, Ilimit=1200 А, Tref=20°C, alpha=0.00403/K. При обрыве Udrop=1e9, Icir=P=0; при КЗ Icir=Ilimit, Udrop=0, R=1e-6 Ом. BYPASSED не обнуляет падение напряжения внутри класса: внешнее включение требует проверки.

## Сглаживающий реактор

[CPP](../../vl80-equipment/src/vl80-smoothing-reactor.cpp) · [H](../../vl80-equipment/include/vl80-smoothing-reactor.h).

L=L0+(Lhour−L0)*clamp(abs(I)/Ihour,0,1). Udrop=R(T)*I+clamp(L*(I−Iprev)/max(dt,1e-6),−Umax,Umax). Первый шаг принимает Iprev=I. Pcu=R*I²; Pthermal=max(Pcu,Pnom*(abs(I)/Inom)^2) при Inom>1. Defaults L0=6 мГн, Lhour=4 мГн, Ihour=1850 А, Rref=6.8 мОм, Umax=350 В, Pnom=30 кВт, Inom=1700 А. R(T) как у переходного. Обрыв: Udrop=1e9, потери=0, Iprev не обновляется. КЗ: Udrop=0, потери=0, Iprev обновляется. Индуктивность не обновляется в аварийных ветвях. Это функциональные приближения, не решение переходных процессов сети. Проверить внешнюю обработку обрыва, восстановление после отказа и фактическую конфигурацию.

## Фактическая конфигурация SOURCE_REVIEWED

[initTractionPower](../../vl80s/src/vl80s-init-traction.cpp) загружает [PRA-48.xml](../../cfg/vehicles/vl80s/PRA-48.xml) для обоих ПРА и [RS-53.xml](../../cfg/vehicles/vl80s/RS-53.xml) для обоих РС. Все числовые defaults, перечисленные выше, совпадают с XML. Фактическое чтение при запуске не проверено. В тяговом шаге падение ПРА вычитается независимо от режима BYPASSED; падение РС вычитается после ВУ. Это подтверждает необходимость отдельной проверки физического смысла BYPASSED. 
