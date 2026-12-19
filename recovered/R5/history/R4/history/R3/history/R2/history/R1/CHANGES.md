# Изменения R1

Основа: RRS_VL80S_RECOVERY_CHECKPOINT.zip, дерево recovered_checkpoint/work/vl80/.

1. В project/vl80s/src/vl80s-step-controls.cpp количество карт control_inputs для однокабинной секции исправлено с 1 на 2: первая кабина плюс общий слот. Добавлен комментарий с обоснованием по RRS 12bcc749.
2. В project/cfg/vehicles/vl80s/vl80s-inactive-iocontroller.xml добавлен обязательный ControlID 187. Все поля скопированы из действующего активного профиля: Switcher, value1=0, 12 позиций, диапазон 0..11, объект VL80_BZTS.

Из 242 файлов проекта изменены 2; остальные 240 совпадают с recovery. Вне project/ добавлены документы и материалы проверки R1.

Сборка и runtime не выполнялись. Полное объяснение — RRS_VL80S_R1_REPORT.md.
