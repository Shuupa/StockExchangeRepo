#include "CautiousTrader.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

CautiousTrader::CautiousTrader()
    : BaseTrader()
{
    std::cout << "CautiousTrader: конструктор по умолчанию\n";
}

CautiousTrader::CautiousTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio, double minGrowth)
    : BaseTrader(name, std::move(portfolio)), minGrowth(minGrowth)
{
    if (minGrowth < 0.0) {
        throw std::invalid_argument("Минимальный рост не может быть отрицательным");
    }
    std::cout << "CautiousTrader: конструктор\n";
}

CautiousTrader::~CautiousTrader() noexcept
{
    std::cout << "CautiousTrader: деструктор\n";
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
    return BaseTrader::Describe() + " [осторожный, минимальный рост " + std::to_string(minGrowth) + "]";
}

std::string CautiousTrader::AuditReport() const
{
    return "Осторожный трейдер " + GetName() + ": порог роста " + std::to_string(minGrowth);
}
