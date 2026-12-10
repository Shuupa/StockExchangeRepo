#pragma once

#include "BaseTrader.hpp"

class AggressiveTrader final : public BaseTrader {
public:
    AggressiveTrader();
    AggressiveTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio);
    AggressiveTrader(const AggressiveTrader&) = default;
    AggressiveTrader(AggressiveTrader&&) noexcept = default;
    AggressiveTrader& operator=(const AggressiveTrader&) = default;
    AggressiveTrader& operator=(AggressiveTrader&&) noexcept = default;
    ~AggressiveTrader() override;

    bool ShouldBuy(double price, double forecastPrice) const override;
    std::unique_ptr<BaseTrader> Clone() const override;
    std::string Describe() const override;
};
