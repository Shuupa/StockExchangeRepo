namespace StockExchangeCSharp;

public sealed class TradeDesk
{
    public void Accept(BaseTrader trader) => Console.WriteLine($"Торговый стол принял: {trader}");
}
