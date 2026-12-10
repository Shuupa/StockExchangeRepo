#pragma once

#include <string>

// Объект поведения: правило расчёта комиссии брокера.
class ICommissionPolicy
{
public:
    virtual ~ICommissionPolicy() noexcept = default;

    virtual double CommissionFor(double amount) const = 0;  // комиссия с суммы сделки
    virtual std::string GetName() const = 0;                // название тарифа
};
