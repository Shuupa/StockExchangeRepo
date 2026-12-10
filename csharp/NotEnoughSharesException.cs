using System;

namespace StockExchangeCSharp;

// Бумаг в обращении меньше, чем просят купить
public class NotEnoughSharesException : Exception
{
    public int Available { get; }

    public NotEnoughSharesException(string title, int requested, int available)
        : base($"недостаточно бумаг «{title}»: запрошено {requested}, в обращении {available}")
    {
        Available = available;
    }
}
