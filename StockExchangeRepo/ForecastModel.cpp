#include "ForecastModel.hpp"

#include <iostream>
#include <stdexcept>

ForecastModel::ForecastModel(const std::shared_ptr<Stock>& source)
    : stock(source), ticker(source ? source->getTicker() : "")
{
    if (!source) {
        throw std::invalid_argument("Stock must not be null");
    }

    std::cout << "ForecastModel created for " << ticker << '\n';
}

ForecastModel::~ForecastModel() noexcept
{
    std::cout << "ForecastModel destroyed for " << ticker << '\n';
}

double ForecastModel::predictPrice(double changePercent) const
{
    const double multiplier = 1.0 + changePercent / 100.0;

    if (multiplier <= 0.0) {
        throw std::invalid_argument(
            "Forecasted price must be positive"
        );
    }

    // Перед использованием проверяем, жива ли акция
    const auto locked = stock.lock();
    if (!locked) {
        throw std::runtime_error("Stock no longer exists: " + ticker);
    }

    return locked->getPrice() * multiplier;
}

void ForecastModel::printForecast(double changePercent) const
{
    // Сначала считаем: если прогноз невозможен, в вывод не попадёт половина строки
    const double forecast = predictPrice(changePercent);

    std::cout << "Forecast for " << ticker
        << " after " << changePercent << "% change: "
        << forecast << '\n';
}
