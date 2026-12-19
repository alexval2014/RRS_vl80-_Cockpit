# Щитки 223 и 224

[Цепи управления](03-control.md) · [Оглавление](README.md)

SOURCE_REVIEWED, база e2bd33f0390883b4e785b5f51667d50a83e72ebd. [223 CPP](../../vl80-equipment/src/shield-223.cpp) · [224 CPP](../../vl80-equipment/src/shield-224.cpp).

| Щиток | Выход | Формула (T — состояние тумблера) | Клавиша |
|---|---|---|---|
| 223 | N88 | N01*T_GV_OFF | P |
| 223 | E14 | N01*T_GV_ON | K, моментная |
| 223 | E15 | N01*T_PANTS | U |
| 223 | E16 | max(E15*T_PANT_FWD, SME_E16) | I |
| 223 | E17 | max(E15*T_PANT_BWD, SME_E17) | O |
| 223 | E1 | N02*T_CTRL_CIRCUIT | J |
| 223 | N151 | N011*T_SPOT_LIGHT | нет в данном методе |
| 223 | N152 | N151*T_SPOT_LIGHT_BRIGHT | нет в данном методе |
| 224 | E18 | N09*T_AUX_MASHINES | T |
| 224 | E9 | N09*T_PHASE_SPLITTER | Shift+F, моментная |
| 224 | N102 | N010*T_COMPRESSORS | 5 |
| 224 | E21–E24 | N010*T_FAN1–4 | Shift+1–4, моментные |
| 224 | N400 | N05*T_SIGNAL_LIGHTS | 6 |
| 224 | E50 | N010*T_SAND_AUTO | 7 |

Фиксируемые тумблеры: Shift+клавиша включает, клавиша без Shift выключает. При external_control или nullptr клавиатура не обрабатывается. XML Tumbler Number/InitState. Моментные команды не являются обратной связью работающей машины. N014 подводится к 224, но не используется в preStep. SME_E16/E17 в вызывающем коде нулевые. Звуки и анимация используют наследованные идентификаторы ВЛ60К (например FAN1 -> TUMBLER_MV2); требуется сверка карты сигналов, не переименовывать автоматически. Радио в звуковых выходах 223 равно нулю. Runtime и заводская сверка OPEN.
