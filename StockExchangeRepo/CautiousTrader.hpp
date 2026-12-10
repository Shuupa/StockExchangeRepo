#pragma once

#include "BaseTrader.hpp"

class CautiousTrader : public BaseTrader {
public:
    CautiousTrader();
    CautiousTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio, double minGrowth = 0.05);
    CautiousTrader(const CautiousTrader&) = default;
    CautiousTrader(CautiousTrader&&) noexcept = default;
    CautiousTrader& operator=(const CautiousTrader&) = default;
    CautiousTrader& operator=(CautiousTrader&&) noexcept = default;
    ~CautiousTrader() override;

    bool ShouldBuy(double price, double forecastPrice) const override;
    std::unique_ptr<BaseTrader> Clone() const override;
    std::string Describe() const override;

private:
    double minGrowth = 0.05;
};
