namespace StockExchangeCSharp;

// В портфеле меньше акций, чем пытаются продать
public class NotEnoughHoldingsException : Exception
{
    public NotEnoughHoldingsException(string ticker, int requested, int held)
        : base($"недостаточно акций {ticker} в портфеле: продаётся {requested}, есть {held}")
    {
    }
}
