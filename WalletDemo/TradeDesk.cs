namespace StockExchangeCSharp;

public sealed class TradeDesk
{
    public void Accept(BaseTrader trader) => Console.WriteLine($"Desk accepted: {trader}");
}
