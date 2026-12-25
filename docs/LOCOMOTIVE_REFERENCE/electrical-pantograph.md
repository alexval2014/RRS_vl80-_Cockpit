# Токоприёмник

[Электрические цепи](02-electrical.md) · [Оглавление](README.md)

![Функциональный тракт](diagrams/electrical/pantograph.svg)

![Скорость подъёма](charts/electrical/pantograph-speed.svg)

График относится к подъёму вдали от цели, не к полному циклу движения; при давлении ниже порога действует отдельная ветвь опускания.

SOURCE_REVIEWED, база 5332735f86a25c9765c2f9fd558b5fc218d51f20. [CPP](../../vl80-equipment/src/pantograph_new.cpp) · [H](../../vl80-equipment/include/pantograph_new.h) · [XML](../../cfg/vehicles/vl80s/pantograph.xml).

Состояния: давление p (МПа), высота H (м). Qc=(p−pc)Kc; dp/dt=−Qc/Vc. Vc=0.01 м³, Kc=0.01, Pmin=0.35 МПа, Pnom=0.5 МПа. Hdown=5.1 м, Hup=7 м, eps=0.05 м. При p>Pmin скорость v=vnom*(p−Pmin)/(Pnom−Pmin), dH/dt=v*cut(Href−H,−eps,eps)/eps. Иначе dH/dt=−vnom*(Pmin−p)/Pmin*min(H−Hdown,eps)/eps. Напряжение и частота выдаются только при is_contact. Ток публикуется отдельным выходом. 

## Дефекты статического анализа

- PANTO-01: MotionTime=2 с читается, но motion_v_nom не пересчитывается и остаётся 1.9/7 м/с. Проверить runtime.
- PANTO-02: условие is_linked && ((Href<Hup)||((Href−Hdown)>ZERO)) не ограничивает высоту с двух сторон. Проверить граничные значения и исправить отдельно.
- Озвучка привязана к давлению, а не фактическому касанию; TODO автора.

Внешняя инфраструктура пока подменена постоянным источником. Заводская сверка OPEN.

[Историческое происхождение PANTO-01/02](history/pre-r5-pantograph-sme.md#проверенные-текущие-отличия). На 64060ff код/конфиг сверены повторно: характеристики и прежние OPEN сохранились; динамика не испытывалась.
