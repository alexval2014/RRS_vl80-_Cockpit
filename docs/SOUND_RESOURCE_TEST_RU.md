# SOUND-OPT-01d — измерение ресурсов на Windows

До испытаний: собрать рабочий банк, проверить XML генератором и audit_sound_bank.py.
Не менять одновременно графические настройки, маршрут, состав, погоду и параметры звука.
Сравнивать одинаковую сборку RRS и одинаковую сцену после полного перезапуска процесса.

| Сценарий | Конфигурация |
|---|---|
| A | Базовый банк без дополнительных привязок |
| B | Тот же банк с дополнительными привязками |
| C | B с отключёнными необязательными звуками |

Для каждого сценария: 3 повторения, 60 секунд стабилизации, 120 секунд записи на стоянке и 120 секунд движения по одинаковому участку. Записать PID, Working Set, Private Bytes, CPU, FPS, число источников и unique из asound.log, ошибки OpenAL. Указать версию ОС, OpenAL, сборку, маршрут, число секций, число вагонов. CPU нормировать одинаковым способом. Сравнить медианы и пики. Не считать PCM оценку измерением RAM. Не утверждать отсутствие утечки без повторных загрузок в одном процессе, если такой режим поддерживается. Не менять глобальный MaxSources без отдельного согласования.

Статус: методика подготовлена, измерения NOT_RUN.


## SOUND-OPT-01e — standalone regression verified

GitHub Actions 50888575279 on 006d7f3: completed success; explicit sound XML and WAV inventory test step success, standalone CMake build, five registered tests and additional brake/RT tests success. Sound feature expansion frozen; software utility work VERIFIED in standalone CI. Full RRS SDK build, working WAV bank, runtime RAM/CPU and acoustic acceptance OPEN. Do not equate standalone regression with full locomotive acceptance. Return to main locomotive work; pending sound bank and runtime acceptance tracked separately. No production changes.
