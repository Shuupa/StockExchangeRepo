using System;

namespace StockExchangeCSharp;

public class Stock : BaseAsset
{
    public string Ticker { get; }

    // Вложенный объект: у копий он либо общий (поверхностная копия), либо свой (глубокая)
    public PriceHistory History { get; private set; }

    // Статическое поле
    private static int _count;

    public Stock(string ticker, string title, double price) : base(title, price)
    {
        if (string.IsNullOrWhiteSpace(ticker)) throw new ArgumentException("Ticker cannot be empty");
        Ticker = ticker;
        History = new PriceHistory();
        History.Add(price);
        _count++;
        Console.WriteLine($"Stock(): {Ticker}");
    }

    // Конструктор копирования: глубокая копия, у копии своя история цен
    public Stock(Stock other) : base(other)
    {
        Ticker = other.Ticker;
        History = new PriceHistory(other.History);
        _count++;
        Console.WriteLine($"Stock(Stock): {Ticker}");
    }

    // Поверхностная копия: MemberwiseClone копирует поля как есть,
    // поэтому History у копии — та же ссылка. Конструкторы при этом не вызываются.
    public Stock ShallowCopy() => (Stock)MemberwiseClone();

    // Глубокая копия через виртуальный метод базового класса
    public override BaseAsset Clone() => new Stock(this);

    // Статический метод
    public static int GetStockCount() => _count;

    public void RecordPrice(double price)
    {
        SetPrice(price);
        History.Add(price);
    }

    // Реализация абстрактного метода
    public override double GetDailyYield() => 2.0;

    // Переопределение с вызовом базового метода
    public override string Describe() => base.Describe() + $" [Тикер: {Ticker}]";

    // Сравнение по содержимому (Equals и GetHashCode)
    public override bool Equals(object? obj)
    {
        if (obj is not Stock other) return false;
        return Ticker == other.Ticker;
    }

    public override int GetHashCode() => Ticker.GetHashCode();
}
