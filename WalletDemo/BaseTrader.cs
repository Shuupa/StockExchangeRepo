using static System.Console;

namespace StockExchangeCSharp;

public abstract class BaseTrader
{
    private static int _createdCount;

    protected int Id { get; private set; }
    public string Name { get; }
    public Portfolio Portfolio { get; private set; }

    public static int CreatedCount => _createdCount;

    // объект поведения; стратегии неизменяемы, поэтому копии могут делить один объект
    private IPositionSizing _sizing = new FixedLot(1);

    // динамическое конфигурирование
    public IPositionSizing Sizing
    {
        get => _sizing;
        set => _sizing = value ?? throw new ArgumentNullException(nameof(value));
    }

    // не virtual: раннее связывание (наследники скрывают его словом new)
    public string GetKind() => "трейдер";

    protected BaseTrader(string name, Portfolio portfolio)
    {
        if (string.IsNullOrWhiteSpace(name))
            throw new ArgumentException("Имя трейдера не может быть пустым", nameof(name));

        Name = name;
        Portfolio = portfolio ?? throw new ArgumentNullException(nameof(portfolio));
        Id = ++_createdCount;
        WriteLine($"BaseTrader: конструктор, {this.Name}");
    }

    // конструктор копирования: глубокая копия
    protected BaseTrader(BaseTrader other)
        : this(other.Name, new Portfolio(other.Portfolio))
    {
        _sizing = other._sizing;
    }

    public abstract bool ShouldBuy(double price, double forecastPrice);

    public abstract BaseTrader DeepCopy();

    // поверхностная копия: тот же объект Portfolio
    public BaseTrader ShallowCopy()
    {
        var copy = (BaseTrader)MemberwiseClone();
        copy.Id = ++_createdCount;
        return copy;
    }

    public virtual string Describe() => $"Трейдер #{Id} {Name}";

    public string GetSurname()
    {
        int space = Name.IndexOf(' ');
        return space < 0 ? "" : Name.Substring(space + 1);
    }

    public void RegisterAt(TradeDesk desk) => desk.Accept(this);

    public void BuyIfGrowth(Stock stock, double forecastPrice, int quantity)
    {
        ArgumentNullException.ThrowIfNull(stock);
        CheckForecast(forecastPrice);

        if (ShouldBuy(stock.Price, forecastPrice))
        {
            WriteLine($"{Name}: покупает {stock.Ticker}");
            Portfolio.BuyStock(stock, quantity);
        }
        else
        {
            WriteLine($"{Name}: не покупает {stock.Ticker}");
        }
    }

    public void SellIfDrop(Stock stock, double forecastPrice, int quantity)
    {
        ArgumentNullException.ThrowIfNull(stock);
        CheckForecast(forecastPrice);

        if (forecastPrice < stock.Price)
        {
            WriteLine($"{Name}: продаёт {stock.Ticker}");
            Portfolio.SellStock(stock, quantity);
        }
        else
        {
            WriteLine($"{Name}: не продаёт {stock.Ticker}");
        }
    }

    // покупка: количество решает объект поведения
    public void BuyBySizing(Stock stock, double forecastPrice)
    {
        ArgumentNullException.ThrowIfNull(stock);
        CheckForecast(forecastPrice);

        if (!ShouldBuy(stock.Price, forecastPrice))
        {
            WriteLine($"{Name}: не покупает {stock.Ticker}");
            return;
        }

        int quantity = Sizing.Quantity(Portfolio.Balance, stock.Price);
        if (quantity == 0)
        {
            WriteLine($"{Name}: денег не хватает даже на одну акцию по стратегии");
            return;
        }

        try
        {
            Portfolio.BuyStock(stock, quantity);
        }
        catch (InsufficientFundsException error)
        {
            // здесь понятно, что делать: купить столько, на сколько хватает денег
            WriteLine($"{Name}: {error.Message}");
            int affordable = (int)(error.Available / stock.Price);
            if (affordable > 0)
                Portfolio.BuyStock(stock, affordable);
        }
    }

    // равны трейдеры одного вида с одинаковым именем
    public override bool Equals(object? obj) =>
        obj is BaseTrader other && GetType() == other.GetType() && Name == other.Name;

    public override int GetHashCode() => HashCode.Combine(GetType(), Name);

    public override string ToString() => Describe();

    private static void CheckForecast(double forecastPrice)
    {
        if (double.IsNaN(forecastPrice) || double.IsInfinity(forecastPrice) || forecastPrice <= 0.0)
            throw new ArgumentException("Прогнозная цена должна быть положительной", nameof(forecastPrice));
    }
}
