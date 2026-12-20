#pragma once

#include <cmath>

// Проект автомата подготовки РТ для симулятора ВЛ80С.
// НЕ подключён к силовому шагу. Не выдаёт разрешение на коммутацию,
// не управляет КЭБ/ЭПВ1 и не заменяет существующую защёлку.
namespace vl80_brake
{
enum class RtPhase { Idle, AwaitAck, AwaitSwitch, AwaitExcitation, AwaitLK,
                     ChainReady, Failed };
enum class RtFailure { None, LostDemand, Emergency, InvalidCommand,
                       HardFault, PairLost, AckLost, SwitchLost,
                       ExcitationLost, LkLost, Deadline, InvalidTiming };

struct RtPreparationLimits
{
    // Секунды модельного времени. Производственных значений пока нет:
    // они должны следовать из конфигурации ЭКГ/49-50 и расписания СМЕ.
    double ack, switching, excitation, lk;
    bool valid() const
    {
        return std::isfinite(ack) && ack > 0 &&
               std::isfinite(switching) && switching > 0 &&
               std::isfinite(excitation) && excitation > 0 &&
               std::isfinite(lk) && lk > 0 &&
               std::isfinite(ack + switching + excitation + lk);
    }
};

struct RtPreparationInput
{
    bool command_valid = false;
    bool service_demand = false; // валидная позиция PT/T
    bool explicit_zero = false;  // именно валидный 0, не отсутствие кадра
    bool lost_demand = false;
    bool emergency = false;
    bool hard_fault = false;     // защита, ГВ, ВУП, ключ, известный отказ и т.п.
    bool pair_present = false;   // не ACK, а отдельный признак допустимой пары
    bool ack = false;            // ACK сессии / принятая команда ведомого
    bool ack_previously_seen = false; // подтверждение текущей сессии до PT/T
    bool switch_ready = false;
    bool excitation_ready = false;
    bool lk_ready = false;
};

struct RtPreparation
{
    RtPhase phase = RtPhase::Idle;
    RtFailure failure = RtFailure::None;
    double phase_elapsed = 0.0;

    bool substitutionRequested() const { return phase == RtPhase::Failed; }
    bool chainReady() const { return phase == RtPhase::ChainReady; }

    // dt — прошедший модельный интервал после предыдущего наблюдения.
    // До силового шага учитывается один dt; повторная оценка после него
    // выполняется с dt=0. В момент входа в эпизод время начинается с нуля.
    // На P после PT/T эпизод не сбрасывается (требуется проверка адаптера).
    void observe(const RtPreparationInput &in, double dt,
                 const RtPreparationLimits &limits)
    {
        const bool active = phase != RtPhase::Idle || in.service_demand;
        // Потеря команды имеет приоритет даже над ошибочно заданным zero.
        if (in.lost_demand) { fail(RtFailure::LostDemand); return; }
        // Экстренное вне эпизода обслуживает независимая штатная защёлка.
        if (in.emergency) {
            if (active) fail(RtFailure::Emergency);
            return;
        }
        if (in.command_valid && in.explicit_zero && !in.service_demand) {
            *this = RtPreparation{};
            return;
        }
        if (!active || phase == RtPhase::Failed) return;
        if (!in.command_valid) { fail(RtFailure::InvalidCommand); return; }
        if (in.hard_fault) { fail(RtFailure::HardFault); return; }
        if (!in.pair_present) { fail(RtFailure::PairLost); return; }
        if (!std::isfinite(dt) || dt < 0 || !limits.valid()) {
            fail(RtFailure::InvalidTiming); return;
        }

        // Уже достигнутый этап не может вернуться к ожиданию.
        if ((phase >= RtPhase::AwaitSwitch || in.ack_previously_seen) && !in.ack)
            { fail(RtFailure::AckLost); return; }
        if (phase >= RtPhase::AwaitExcitation && !in.switch_ready)
            { fail(RtFailure::SwitchLost); return; }
        if (phase >= RtPhase::AwaitLK && !in.excitation_ready)
            { fail(RtFailure::ExcitationLost); return; }
        if (phase == RtPhase::ChainReady && !in.lk_ready)
            { fail(RtFailure::LkLost); return; }

        if (phase == RtPhase::Idle) {
            phase = RtPhase::AwaitAck;
            phase_elapsed = 0;
        } else if (phase != RtPhase::ChainReady) {
            phase_elapsed += dt;
            // На границе срока считаем ожидание завершившимся отказом:
            // запоздалое подтверждение не снимает запрос автоматически.
            if (phase_elapsed >= limitFor(phase, limits)) {
                fail(RtFailure::Deadline); return;
            }
        }

        // Один снимок может сразу подтверждать несколько этапов.
        if (phase == RtPhase::AwaitAck && in.ack) advance(RtPhase::AwaitSwitch);
        if (phase == RtPhase::AwaitSwitch && in.switch_ready)
            advance(RtPhase::AwaitExcitation);
        if (phase == RtPhase::AwaitExcitation && in.excitation_ready)
            advance(RtPhase::AwaitLK);
        if (phase == RtPhase::AwaitLK && in.lk_ready) advance(RtPhase::ChainReady);
    }

private:
    void advance(RtPhase next) { phase = next; phase_elapsed = 0; }
    void fail(RtFailure reason)
    {
        // Сохраняем первопричину до валидного нуля.
        if (phase != RtPhase::Failed) { phase = RtPhase::Failed; failure = reason; }
    }
    static double limitFor(RtPhase p, const RtPreparationLimits &l)
    {
        switch (p) {
        case RtPhase::AwaitAck: return l.ack;
        case RtPhase::AwaitSwitch: return l.switching;
        case RtPhase::AwaitExcitation: return l.excitation;
        case RtPhase::AwaitLK: return l.lk;
        default: return 0;
        }
    }
};
}
