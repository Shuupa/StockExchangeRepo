#include "Wallet.hpp"
#include "WalletExceptions.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

Wallet::Wallet()
    : balance(0.0)
{
    std::cout << "Кошелёк создан: баланс " << balance << '\n';
}

Wallet::Wallet(double balance)
    : balance(balance)
{
    if (!std::isfinite(balance) || balance < 0.0) {
        throw std::invalid_argument("Баланс кошелька не может быть отрицательным");
    }

    std::cout << "Кошелёк создан: баланс " << this->balance << '\n';
}

Wallet::~Wallet() noexcept
{
    std::cout << "Кошелёк уничтожен: баланс " << balance << '\n';
}

double Wallet::getBalance() const
{
    return balance;
}

void Wallet::deposit(double amount)
{
    if (!std::isfinite(amount) || amount <= 0.0) {
        throw std::invalid_argument("Сумма пополнения должна быть положительной");
    }

    balance += amount;
}

void Wallet::withdraw(double amount)
{
    if (!std::isfinite(amount) || amount <= 0.0) {
        throw std::invalid_argument("Сумма снятия должна быть положительной");
    }

    if (amount > balance) {
        throw InsufficientFundsException(amount, balance);
    }

    balance -= amount;
}

void Wallet::printInfo() const
{
    std::cout << "Баланс кошелька: " << balance << '\n';
}