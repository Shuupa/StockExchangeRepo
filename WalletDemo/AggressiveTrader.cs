namespace StockExchangeCSharp;

// sealed: наследование запрещено
public sealed class AggressiveTrader : BaseTrader
{
    public AggressiveTrader(string name, Portfolio portfolio)
        : base(name, portfolio)
    {
    }

    public AggressiveTrader(AggressiveTrader other)
        : base(other)
    {
    }

    public new string GetKind() => "агрессивный";

    public override bool ShouldBuy(double price, double forecastPrice) => forecastPrice > price;

    public override BaseTrader DeepCopy() => new AggressiveTrader(this);

    // без вызова метода базового класса
    public override string Describe() => $"Агрессивный трейдер #{Id}: {Name}";
}
