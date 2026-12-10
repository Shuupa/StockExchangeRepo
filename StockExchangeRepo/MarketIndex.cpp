#include "MarketIndex.hpp"
#include <iostream>

MarketIndex::MarketIndex(const std::string& title, double value)
    : BaseAsset(title, value)
{
    std::cout << "MarketIndex(): " << title << "\n";
}

MarketIndex::~MarketIndex() noexcept
{
    std::cout << "~MarketIndex(): " << GetTitle() << "\n";
}

double MarketIndex::GetDailyYield() const { return 0.0; }

std::string MarketIndex::Describe() const
{
    return "Индекс: " + GetTitle() + ", значение: " + std::to_string(GetPrice());
}

std::unique_ptr<BaseAsset> MarketIndex::Clone() const
{
    return std::make_unique<MarketIndex>(*this);
}
