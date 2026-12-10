using System;

namespace StockExchangeCSharp;

// Биржевой индекс: за ним следят, но купить его напрямую нельзя, поэтому ITradable не реализует
public sealed class MarketIndex : BaseAsset
{
    public MarketIndex(string title, double value) : base(title, value)
    {
        Console.WriteLine($"MarketIndex(): {title}");
    }

    public MarketIndex(MarketIndex other) : base(other)
    {
    }

    public override BaseAsset Clone() => new MarketIndex(this);

    public override double GetDailyYield() => 0.0;

    public override string Describe() => $"Индекс: {Title}, значение: {Price:F2}";

    // скрывает BaseAsset.GetKind (не virtual): раннее связывание
    public new string GetKind() => "индекс";
}
