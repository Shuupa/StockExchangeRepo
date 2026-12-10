#include "CautiousTrader.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

CautiousTrader::CautiousTrader()
    : BaseTrader()
{
    std::cout << "CautiousTrader default constructor\n";
}

CautiousTrader::CautiousTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio, double minGrowth)
    : BaseTrader(name, std::move(portfolio)), minGrowth(minGrowth)
{
    if (minGrowth < 0.0) {
        throw std::invalid_argument("Minimal growth cannot be negative");
    }
    std::cout << "CautiousTrader constructor\n";
}

CautiousTrader::~CautiousTrader()
{
    std::cout << "CautiousTrader destructor\n";
}

bool CautiousTrader::ShouldBuy(double price, double forecastPrice) const
{
    return forecastPrice > price * (1.0 + minGrowth);
}

std::unique_ptr<BaseTrader> CautiousTrader::Clone() const
{
    return std::make_unique<CautiousTrader>(*this);
}

std::string CautiousTrader::Describe() const
{
    return BaseTrader::Describe() + " [cautious, min growth " + std::to_string(minGrowth) + "]";
}
