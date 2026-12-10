#include "Portfolio.hpp"

#include <iostream>
#include <stdexcept>

Portfolio::Portfolio(const std::string& name, double startBalance)
    : name(name), wallet(startBalance)
{
    if (name.empty()) {
        throw std::invalid_argument("Название портфеля не может быть пустым");
    }

    std::cout << "Портфель создан: " << this->name << '\n';
}

Portfolio::~Portfolio()
{
    std::cout << "Портфель уничтожен: " << name << '\n';
}

int Portfolio::getShares(const std::string& ticker) const
{
    auto item = shares.find(ticker);

    if (item == shares.end()) {
        return 0;
    }

    return item->second;
}

void Portfolio::buyStock(const Stock& stock, int quantity)
{
    if (quantity <= 0) {
        throw std::invalid_argument("Количество должно быть положительным");
    }

    const double cost = stock.getPrice() * quantity;

    if (cost > wallet.getBalance()) {
        throw std::invalid_argument("Недостаточно денег для покупки акций");
    }

    wallet.withdraw(cost);
    shares[stock.getTicker()] += quantity;

    std::cout << "Куплено " << quantity << " x " << stock.getTicker()
        << " на сумму " << cost << '\n';
}

void Portfolio::sellStock(const Stock& stock, int quantity)
{
    if (quantity <= 0) {
        throw std::invalid_argument("Количество должно быть положительным");
    }

    if (quantity > getShares(stock.getTicker())) {
        throw std::invalid_argument("Нельзя продать больше акций, чем есть");
    }

    const double income = stock.getPrice() * quantity;

    wallet.deposit(income);
    shares[stock.getTicker()] -= quantity;

    std::cout << "Продано " << quantity << " x " << stock.getTicker()
        << " на сумму " << income << '\n';
}

void Portfolio::printInfo() const
{
    std::cout << "Портфель: " << name << '\n';
    wallet.printInfo();

    for (const auto& item : shares) {
        std::cout << "  " << item.first << ": "
            << item.second << " шт.\n";
    }
}