using System;

namespace StockExchangeCSharp;

public sealed class Bond : BaseAsset, ITradable // sealed запрещает наследование
{
    public double CouponRate { get; }

    // Облигаций в обращении (можно купить)
    private int _available;

    public int Available => _available;

    public Bond(string title, double price, double couponRate, int available = 100) : base(title, price)
    {
        if (available < 0) throw new ArgumentException("Available must not be negative");
        CouponRate = couponRate;
        _available = available;
        Console.WriteLine($"Bond(): {title}");
    }

    // Конструктор копирования
    public Bond(Bond other) : base(other)
    {
        CouponRate = other.CouponRate;
        _available = other._available;
    }

    public override BaseAsset Clone() => new Bond(this);

    // ITradable. Проверки идут до изменения состояния: при исключении объект остаётся прежним.
    public void Buy(int quantity)
    {
        if (quantity <= 0) throw new InvalidQuantityException(quantity);
        if (quantity > _available) throw new NotEnoughSharesException(Title, quantity, _available);
        _available -= quantity;
        Console.WriteLine($"куплено {quantity} шт.: {Title}, осталось в обращении {_available}");
    }

    public void Sell(int quantity)
    {
        if (quantity <= 0) throw new InvalidQuantityException(quantity);
        _available += quantity;
        Console.WriteLine($"продано {quantity} шт.: {Title}, в обращении {_available}");
    }

    // скрывает BaseAsset.GetKind (не virtual): раннее связывание
    public new string GetKind() => "облигация";

    public override double GetDailyYield() => CouponRate / 365.0;

    // Переопределение без вызова базового метода
    public override string Describe() => $"Облигация: {Title}, купон: {CouponRate:F2}%";
}
