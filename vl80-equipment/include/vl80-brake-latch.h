#pragma once
// Shared production latch transition; no Qt or RRS dependencies.
namespace vl80_brake {
inline void updateSubstitutionLatch(bool rheostatic_requested,
    bool electrical_substitution_request, bool emergency_request,
    bool brake_command_zero, bool vup1_closed, bool vup2_closed,
    bool &substitution_latched, bool &recovery_armed)
{
    // Электрический срыв РТ при тормозной команде требует
    // автоматического пневматического замещения.
    if (rheostatic_requested &&
        electrical_substitution_request)
    {
        substitution_latched = true;
        recovery_armed = false;
    }

    // При экстренном / автостопном торможении включаем местное
    // пневматическое торможение независимо от БУРТ.
    if (emergency_request)
    {
        substitution_latched = true;
        recovery_armed = false;
    }

    // Для исключения автоколебаний "РТ -> замещение -> РТ"
    // после срыва машинист должен снять тормозную команду.
    if (substitution_latched &&
        brake_command_zero &&
        !electrical_substitution_request &&
        !emergency_request)
    {
        recovery_armed = true;
    }

    // После снятия команды ждём реального отпуска ТЦ ниже
    // уставки возврата ВУП2 и восстановления ТМ.
    if (substitution_latched &&
        recovery_armed &&
        vup1_closed &&
        vup2_closed &&
        brake_command_zero)
    {
        substitution_latched = false;
        recovery_armed = false;
    }
}
}
