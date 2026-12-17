#pragma once

#include "BaseTrader.hpp"
#include "IAuditable.hpp"

class CautiousTrader : public BaseTrader, public IAuditable {
public:
    CautiousTrader();
    CautiousTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio, double minGrowth = 0.05);
    CautiousTrader(const CautiousTrader&) = default;
    CautiousTrader(CautiousTrader&&) noexcept = default;
    CautiousTrader& operator=(const CautiousTrader&) = default;
    CautiousTrader& operator=(CautiousTrader&&) noexcept = default;
    ~CautiousTrader() noexcept override;

    // скрывает BaseTrader::GetKind
    std::string GetKind() const { return "осторожный"; }

    bool ShouldBuy(double price, double forecastPrice) const override;
    std::unique_ptr<BaseTrader> Clone() const override;
    std::string Describe() const override;
    std::string AuditReport() const override;

private:
    double minGrowth = 0.05;
};
