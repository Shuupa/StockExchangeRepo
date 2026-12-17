#pragma once

#include "ForecastModel.hpp"

#include <memory>
#include <string>

class StockExchange {
private:
    std::string name;
    ForecastModel model;

public:
    StockExchange(const std::string& name, const std::shared_ptr<Stock>& stock);
    ~StockExchange() noexcept;

    void showForecast(double changePercent) const;
    void printInfo() const;
};
