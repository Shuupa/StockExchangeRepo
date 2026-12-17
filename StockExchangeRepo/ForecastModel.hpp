#pragma once

#include "Stock.hpp"

#include <memory>
#include <string>

class ForecastModel {
private:
    // Модель только наблюдает за акцией: владеет ей тот, кто её создал.
    std::weak_ptr<Stock> stock;
    // Копия тикера: нужна в деструкторе, когда акции может уже не быть.
    std::string ticker;

public:
    explicit ForecastModel(const std::shared_ptr<Stock>& source);
    ~ForecastModel() noexcept;

    double predictPrice(double changePercent) const;
    void printForecast(double changePercent) const;
};
