namespace StockExchangeCSharp;

public class CautiousTrader : BaseTrader, IAuditable
{
    public new string GetKind() => "осторожный";

    public string AuditReport() => $"Осторожный трейдер {Name}: порог роста {_minGrowth}";

    private readonly double _minGrowth;

    public CautiousTrader(string name, Portfolio portfolio, double minGrowth = 0.05)
        : base(name, portfolio)
    {
        if (minGrowth < 0.0)
            throw new ArgumentException("Минимальный рост не может быть отрицательным", nameof(minGrowth));

        _minGrowth = minGrowth;
    }

    public CautiousTrader(CautiousTrader other)
        : base(other)
    {
        _minGrowth = other._minGrowth;
    }

    public override bool ShouldBuy(double price, double forecastPrice) =>
        forecastPrice > price * (1.0 + _minGrowth);

    public override BaseTrader DeepCopy() => new CautiousTrader(this);

    // с вызовом метода базового класса
    public override string Describe() => $"{base.Describe()} [осторожный, минимальный рост {_minGrowth}]";
}
