#pragma once

#include <stdexcept>
#include <string>

// Денег в кошельке меньше, чем нужно для операции.
class InsufficientFundsException : public std::runtime_error
{
private:
    double m_available;

public:
    InsufficientFundsException(double requested, double available)
        : std::runtime_error{ "недостаточно денег: нужно " + std::to_string(requested)
                              + ", есть " + std::to_string(available) }
        , m_available{ available }
    {}

    double GetAvailable() const noexcept { return m_available; }
};

// В портфеле меньше акций, чем пытаются продать.
class NotEnoughHoldingsException : public std::runtime_error
{
public:
    NotEnoughHoldingsException(const std::string& ticker, int requested, int held)
        : std::runtime_error{ "недостаточно акций " + ticker + " в портфеле: продаётся "
                              + std::to_string(requested) + ", есть " + std::to_string(held) }
    {}
};
