#include "BaseTrader.hpp"
#include "TradeDesk.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

void CheckForecast(double forecastPrice)
{
    if (!std::isfinite(forecastPrice) || forecastPrice <= 0.0) {
        throw std::invalid_argument("Forecast price must be positive");
    }
}

std::shared_ptr<Portfolio> CopyPortfolio(const std::shared_ptr<Portfolio>& source)
{
    return source ? std::make_shared<Portfolio>(*source) : nullptr;
}

}

int BaseTrader::createdCount = 0;

BaseTrader::BaseTrader()
    : BaseTrader("Unnamed Trader", std::make_shared<Portfolio>("Empty", 0.0))
{
    std::cout << "BaseTrader default constructor\n";
}

BaseTrader::BaseTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio)
    : id(++createdCount), name(name), portfolio(std::move(portfolio))
{
    if (this->name.empty()) {
        throw std::invalid_argument("Trader name cannot be empty");
    }
    if (!this->portfolio) {
        throw std::invalid_argument("Trader needs a portfolio");
    }
    std::cout << "BaseTrader constructor: " << this->name << '\n';
}

BaseTrader::BaseTrader(const BaseTrader& other)
    : id(++createdCount), name(other.name), portfolio(CopyPortfolio(other.portfolio))
{
    std::cout << "BaseTrader copy constructor: " << name << '\n';
}

BaseTrader::BaseTrader(BaseTrader&& other) noexcept
    : id(other.id), name(std::move(other.name)), portfolio(std::move(other.portfolio))
{
    std::cout << "BaseTrader move constructor: " << name << '\n';
}

BaseTrader& BaseTrader::operator=(const BaseTrader& other)
{
    if (this != &other) {
        auto portfolioCopy = CopyPortfolio(other.portfolio);
        name = other.name;
        portfolio = std::move(portfolioCopy);
    }
    return *this;
}

BaseTrader& BaseTrader::operator=(BaseTrader&& other) noexcept
{
    if (this != &other) {
        name = std::move(other.name);
        portfolio = std::move(other.portfolio);
    }
    return *this;
}

BaseTrader::~BaseTrader()
{
    std::cout << "BaseTrader destructor: " << name << '\n';
}

std::string BaseTrader::Describe() const
{
    return "Trader #" + std::to_string(id) + " " + name;
}

void BaseTrader::BuyIfGrowth(const Stock& stock, double forecastPrice, int quantity)
{
    CheckForecast(forecastPrice);

    if (ShouldBuy(stock.getPrice(), forecastPrice)) {
        std::cout << name << ": buying " << stock.getTicker() << '\n';
        portfolio->buyStock(stock, quantity);
    }
    else {
        std::cout << name << ": not buying " << stock.getTicker() << '\n';
    }
}

void BaseTrader::SellIfDrop(const Stock& stock, double forecastPrice, int quantity)
{
    CheckForecast(forecastPrice);

    if (forecastPrice < stock.getPrice()) {
        std::cout << name << ": selling " << stock.getTicker() << '\n';
        portfolio->sellStock(stock, quantity);
    }
    else {
        std::cout << name << ": not selling " << stock.getTicker() << '\n';
    }
}

void BaseTrader::Rename(const std::string& newName)
{
    if (newName.empty()) {
        throw std::invalid_argument("Trader name cannot be empty");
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
