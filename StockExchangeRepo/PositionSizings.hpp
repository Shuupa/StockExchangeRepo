#pragma once

#include "IPositionSizing.hpp"

#include <stdexcept>

// Всегда одно и то же количество.
class FixedLot final : public IPositionSizing
{
private:
    int m_lot;

public:
    explicit FixedLot(int lot)
        : m_lot{ lot }
    {
        if (lot <= 0)
        {
            throw std::invalid_argument{ "FixedLot: размер лота должен быть положительным" };
        }
    }

    int Quantity(double, double) const override { return m_lot; }
    std::string GetName() const override { return "фиксированный лот " + std::to_string(m_lot); }
    std::unique_ptr<IPositionSizing> Clone() const override { return std::make_unique<FixedLot>(*this); }
};

// Покупка на заданную долю свободных денег.
class BalanceShare final : public IPositionSizing
{
private:
    int m_percent;

public:
    explicit BalanceShare(int percent)
        : m_percent{ percent }
    {
        if (percent <= 0 || percent > 100)
        {
            throw std::invalid_argument{ "BalanceShare: доля должна быть от 1 до 100%" };
        }
    }

    int Quantity(double balance, double price) const override
    {
        return static_cast<int>(balance * m_percent / 100.0 / price);
    }

    std::string GetName() const override { return std::to_string(m_percent) + "% баланса"; }
    std::unique_ptr<IPositionSizing> Clone() const override { return std::make_unique<BalanceShare>(*this); }
};
