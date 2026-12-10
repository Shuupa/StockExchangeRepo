#include "Bond.hpp"
#include "TradeExceptions.hpp"
#include <iostream>
#include <stdexcept>

Bond::Bond(const std::string& title, double price, double couponRate, int available)
    : BaseAsset(title, price), ITradable(), m_couponRate(couponRate), m_available(available)
{
    if (available < 0) throw std::invalid_argument("Available must not be negative");
    std::cout << "Bond(): " << title << "\n";
}

Bond::~Bond() noexcept {
    std::cout << "~Bond(): " << GetTitle() << "\n";
}

double Bond::GetDailyYield() const { return m_couponRate / 365.0; }

std::string Bond::Describe() const {
    return "Облигация: " + GetTitle() + ", купон: " + std::to_string(m_couponRate) + "%";
}

std::unique_ptr<BaseAsset> Bond::Clone() const {
    return std::make_unique<Bond>(*this);
}

void Bond::Buy(int quantity) {
    CheckQuantity(quantity);
    if (quantity > m_available) {
        throw NotEnoughSharesException(GetTitle(), quantity, m_available);
    }
    m_available -= quantity;
    std::cout << "куплено " << quantity << " шт.: " << GetTitle() << ", осталось в обращении " << m_available << "\n";
}

void Bond::Sell(int quantity) {
    CheckQuantity(quantity);
    m_available += quantity;
    std::cout << "продано " << quantity << " шт.: " << GetTitle() << ", в обращении " << m_available << "\n";
}

int Bond::GetAvailable() const { return m_available; }
