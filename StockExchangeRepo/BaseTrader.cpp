#include "BaseTrader.hpp"
#include "PositionSizings.hpp"
#include "TradeDesk.hpp"
#include "WalletExceptions.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void CheckForecast(double forecastPrice)
{
    if (!std::isfinite(forecastPrice) || forecastPrice <= 0.0) {
        throw std::invalid_argument("Прогнозная цена должна быть положительной");
    }
}

std::shared_ptr<Portfolio> CopyPortfolio(const std::shared_ptr<Portfolio>& source)
{
    return source ? std::make_shared<Portfolio>(*source) : nullptr;
}

std::unique_ptr<IPositionSizing> CopySizing(const std::unique_ptr<IPositionSizing>& source)
{
    return source ? source->Clone() : nullptr;
}

}

int BaseTrader::createdCount = 0;

BaseTrader::BaseTrader()
    : BaseTrader("Безымянный трейдер", std::make_shared<Portfolio>("Пустой", 0.0))
{
    std::cout << "BaseTrader: конструктор по умолчанию\n";
}

BaseTrader::BaseTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio)
    : id(++createdCount), name(name), portfolio(std::move(portfolio)), sizing(std::make_unique<FixedLot>(1))
{
    if (this->name.empty()) {
        throw std::invalid_argument("Имя трейдера не может быть пустым");
    }
    if (!this->portfolio) {
        throw std::invalid_argument("Трейдеру нужен портфель");
    }
    std::cout << "BaseTrader: конструктор, " << this->name << '\n';
}

BaseTrader::BaseTrader(const BaseTrader& other)
    : id(++createdCount), name(other.name), portfolio(CopyPortfolio(other.portfolio)),
      sizing(CopySizing(other.sizing))
{
    std::cout << "BaseTrader: конструктор копирования, " << name << '\n';
}

BaseTrader::BaseTrader(BaseTrader&& other) noexcept
    : id(other.id), name(std::move(other.name)), portfolio(std::move(other.portfolio)),
      sizing(std::move(other.sizing))
{
    std::cout << "BaseTrader: конструктор перемещения, " << name << '\n';
}

BaseTrader& BaseTrader::operator=(const BaseTrader& other)
{
    if (this != &other) {
        auto portfolioCopy = CopyPortfolio(other.portfolio);
        auto sizingCopy = CopySizing(other.sizing);
        name = other.name;
        portfolio = std::move(portfolioCopy);
        sizing = std::move(sizingCopy);
    }
    return *this;
}

BaseTrader& BaseTrader::operator=(BaseTrader&& other) noexcept
{
    if (this != &other) {
        name = std::move(other.name);
        portfolio = std::move(other.portfolio);
        sizing = std::move(other.sizing);
    }
    return *this;
}

BaseTrader::~BaseTrader() noexcept
{
    std::cout << "BaseTrader: деструктор, " << name << '\n';
}

std::string BaseTrader::Describe() const
{
    return "Трейдер #" + std::to_string(id) + " " + name;
}

void BaseTrader::BuyIfGrowth(const Stock& stock, double forecastPrice, int quantity)
{
    CheckForecast(forecastPrice);

    if (ShouldBuy(stock.getPrice(), forecastPrice)) {
        std::cout << name << ": покупает " << stock.getTicker() << '\n';
        portfolio->buyStock(stock, quantity);
    }
    else {
        std::cout << name << ": не покупает " << stock.getTicker() << '\n';
    }
}

void BaseTrader::SellIfDrop(const Stock& stock, double forecastPrice, int quantity)
{
    CheckForecast(forecastPrice);

    if (forecastPrice < stock.getPrice()) {
        std::cout << name << ": продаёт " << stock.getTicker() << '\n';
        portfolio->sellStock(stock, quantity);
    }
    else {
        std::cout << name << ": не продаёт " << stock.getTicker() << '\n';
    }
}

void BaseTrader::SetSizing(std::unique_ptr<IPositionSizing> newSizing)
{
    if (!newSizing) {
        throw std::invalid_argument("Стратегия не задана");
    }
    sizing = std::move(newSizing);
}

std::string BaseTrader::GetSizingName() const { return sizing->GetName(); }

void BaseTrader::BuyBySizing(const Stock& stock, double forecastPrice)
{
    CheckForecast(forecastPrice);

    if (!ShouldBuy(stock.getPrice(), forecastPrice)) {
        std::cout << name << ": не покупает " << stock.getTicker() << '\n';
        return;
    }

    const int quantity = sizing->Quantity(portfolio->getBalance(), stock.getPrice());
    if (quantity == 0) {
        std::cout << name << ": денег не хватает даже на одну акцию по стратегии\n";
        return;
    }

    try {
        portfolio->buyStock(stock, quantity);
    }
    catch (const InsufficientFundsException& error) {
        // здесь понятно, что делать: купить столько, на сколько хватает денег
        std::cout << name << ": " << error.what() << '\n';
        const int affordable = static_cast<int>(error.GetAvailable() / stock.getPrice());
        if (affordable > 0) {
            portfolio->buyStock(stock, affordable);
        }
    }
}

void BaseTrader::Rename(const std::string& newName)
{
    if (newName.empty()) {
        throw std::invalid_argument("Имя трейдера не может быть пустым");
    }
    name = newName;
}

const std::string& BaseTrader::GetName() const { return name; }

std::string BaseTrader::GetSurname() const
{
    const auto space = name.find(' ');
    return space == std::string::npos ? "" : name.substr(space + 1);
}

std::shared_ptr<Portfolio> BaseTrader::SharePortfolio() const { return portfolio; }

void BaseTrader::RegisterAt(TradeDesk& desk) const { desk.Accept(*this); }

int BaseTrader::GetCreatedCount() { return createdCount; }

int BaseTrader::GetId() const { return id; }
