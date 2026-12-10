using System;

namespace StockExchangeCSharp;

public class Stock : BaseAsset, ITradable, IComparable<Stock>
{
    public string Ticker { get; }

    // Вложенный объект: у копий он либо общий (поверхностная копия), либо свой (глубокая)
    public PriceHistory History { get; private set; }

    // Статическое поле
    private static int _count;

    // Бумаг в обращении (можно купить)
    private int _available;

    public int Available => _available;

    public Stock(string ticker, string title, double price, int available = 100) : base(title, price)
    {
        if (available < 0) throw new ArgumentException("Available must not be negative");
        _available = available;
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
        _available = other._available;
        History = new PriceHistory(other.History);
        _count++;
        Console.WriteLine($"Stock(Stock): {Ticker}");
    }

    // Поверхностная копия: MemberwiseClone копирует поля как есть,
    // поэтому History у копии — та же ссылка. Конструкторы при этом не вызываются.
    public Stock ShallowCopy() => (Stock)MemberwiseClone();

    // Глубокая копия через виртуальный метод базового класса
    public override BaseAsset Clone() => new Stock(this);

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

    // IComparable<Stock>: порядок по тикеру (работает List.Sort)
    public int CompareTo(Stock? other) => string.Compare(Ticker, other?.Ticker, StringComparison.Ordinal);

    // скрывает BaseAsset.GetKind (не virtual): раннее связывание
    public new string GetKind() => "акция";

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
