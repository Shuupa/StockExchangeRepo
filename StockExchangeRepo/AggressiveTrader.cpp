#include "AggressiveTrader.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

AggressiveTrader::AggressiveTrader()
    : BaseTrader()
{
    std::cout << "AggressiveTrader: конструктор по умолчанию\n";
}

AggressiveTrader::AggressiveTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio)
    : BaseTrader(name, std::move(portfolio))
{
    std::cout << "AggressiveTrader: конструктор\n";
}

AggressiveTrader::~AggressiveTrader() noexcept
{
    std::cout << "AggressiveTrader: деструктор\n";
}

bool AggressiveTrader::ShouldBuy(double price, double forecastPrice) const
{
    return forecastPrice > price;
}

std::unique_ptr<BaseTrader> AggressiveTrader::Clone() const
{
    return std::make_unique<AggressiveTrader>(*this);
}

std::string AggressiveTrader::Describe() const
{
    return "Агрессивный трейдер #" + std::to_string(GetId()) + ": " + GetName();
}
