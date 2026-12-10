using System;

namespace StockExchangeCSharp;

public sealed class Wallet
{
    public double Balance { get; private set; }

    public Wallet(double balance = 0.0)
    {
        if (double.IsNaN(balance) || double.IsInfinity(balance) || balance < 0.0)
            throw new ArgumentException("Баланс кошелька не может быть отрицательным", nameof(balance));

        Balance = balance;

        Console.WriteLine($"Кошелёк создан: баланс {Balance}");
    }

    public void Deposit(double amount)
    {
        if (double.IsNaN(amount) || double.IsInfinity(amount) || amount <= 0.0)
            throw new ArgumentException("Сумма пополнения должна быть положительной", nameof(amount));

        Balance += amount;
    }

    public void Withdraw(double amount)
    {
        if (double.IsNaN(amount) || double.IsInfinity(amount) || amount <= 0.0)
            throw new ArgumentException("Сумма снятия должна быть положительной", nameof(amount));

        if (amount > Balance)
            throw new ArgumentException("В кошельке недостаточно денег", nameof(amount));

        Balance -= amount;
    }

    public override string ToString() => $"Баланс кошелька: {Balance}";
}
