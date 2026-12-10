#pragma once
#include "BaseAsset.hpp"

// Биржевой индекс: за ним следят, но купить его напрямую нельзя, поэтому ITradable не реализует.
class MarketIndex final : public BaseAsset
{
public:
    MarketIndex(const std::string& title, double value);
    MarketIndex(const MarketIndex& other) = default;
    MarketIndex(MarketIndex&& other) noexcept = default;
    MarketIndex& operator=(const MarketIndex& other) = default;
    MarketIndex& operator=(MarketIndex&& other) noexcept = default;
    ~MarketIndex() noexcept override;

    double GetDailyYield() const override;
    std::string Describe() const override;
    std::unique_ptr<BaseAsset> Clone() const override;

    // скрывает BaseAsset::GetKind (не virtual): раннее связывание
    std::string GetKind() const { return "индекс"; }
};
