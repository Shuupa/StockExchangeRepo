using System;
using System.Collections.Generic;
using System.Text;

namespace StockExchangeCSharp;

public sealed class Portfolio : IAuditable, IComparable<Portfolio>
{
    public string Name { get; }

    private readonly Wallet _wallet; // композиция: часть создается внутри и наружу не отдается
    private readonly SortedDictionary<string, int> _shares = new(); // отсортирован, как std::map

    public Portfolio(string name, double startBalance)
    {
        if (string.IsNullOrWhiteSpace(name))
            throw new ArgumentException("Название портфеля не может быть пустым", nameof(name));

        Name = name;
        _wallet = new Wallet(startBalance);

        Console.WriteLine($"Портфель создан: {Name}");
    }

    // конструктор копирования: свой кошелек и свой словарь акций
    public Portfolio(Portfolio other)
    {
        Name = other.Name;
        _wallet = new Wallet(other._wallet.Balance);
        _shares = new SortedDictionary<string, int>(other._shares);
    }

    public int GetShares(string ticker) =>
        _shares.TryGetValue(ticker, out int count) ? count : 0;

    public void BuyStock(Stock stock, int quantity)
    {
        ArgumentNullException.ThrowIfNull(stock);

        if (quantity <= 0)
            throw new ArgumentException("Количество должно быть положительным", nameof(quantity));

        double cost = stock.Price * quantity;

        if (cost > _wallet.Balance)
            throw new InsufficientFundsException(cost, _wallet.Balance);

        _wallet.Withdraw(cost);
        _shares[stock.Ticker] = GetShares(stock.Ticker) + quantity;

        Console.WriteLine($"Куплено {quantity} x {stock.Ticker} на сумму {cost}");
    }

    public void SellStock(Stock stock, int quantity)
    {
        ArgumentNullException.ThrowIfNull(stock);

        if (quantity <= 0)
            throw new ArgumentException("Количество должно быть положительным", nameof(quantity));

        if (quantity > GetShares(stock.Ticker))
            throw new NotEnoughHoldingsException(stock.Ticker, quantity, GetShares(stock.Ticker));

        double income = stock.Price * quantity;

        _wallet.Deposit(income);
        _shares[stock.Ticker] -= quantity;

        Console.WriteLine($"Продано {quantity} x {stock.Ticker} на сумму {income}");
    }

    public double Balance => _wallet.Balance;

    public string AuditReport() => $"Портфель {Name}: свободно {Balance}";

    // IComparable<Portfolio>: порядок по названию (работает List.Sort)
    public int CompareTo(Portfolio? other) => string.Compare(Name, other?.Name, StringComparison.CurrentCulture);

    public override string ToString()
    {
        var text = new StringBuilder();
        text.AppendLine($"Портфель: {Name}");
        text.Append(_wallet);

        foreach (var item in _shares)
            text.Append($"\n  {item.Key}: {item.Value} шт.");

        return text.ToString();
    }
}
