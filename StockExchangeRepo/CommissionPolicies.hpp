#pragma once

#include "ICommissionPolicy.hpp"

#include <algorithm>

// Стандартный тариф: 0,5% от суммы сделки.
class StandardCommission final : public ICommissionPolicy
{
private:
    static constexpr double RATE = 0.005;

public:
    double CommissionFor(double amount) const override { return amount * RATE; }
    std::string GetName() const override { return "Стандартный (0,5%)"; }
};

// Премиальный тариф: 0,1%, но не менее 1 руб.
class PremiumCommission final : public ICommissionPolicy
{
private:
    static constexpr double RATE = 0.001;
    static constexpr double MIN_FEE = 1.0;

public:
    double CommissionFor(double amount) const override { return std::max(amount * RATE, MIN_FEE); }
    std::string GetName() const override { return "Премиальный (0,1%, не менее 1 руб.)"; }
};

// Без комиссии (например, для сотрудников).
class NoCommission final : public ICommissionPolicy
{
public:
    double CommissionFor(double) const override { return 0.0; }
    std::string GetName() const override { return "Без комиссии"; }
};
