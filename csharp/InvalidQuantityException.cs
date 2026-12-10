using System;

namespace StockExchangeCSharp;

// Количество не положительное: нарушение правила
public class InvalidQuantityException : Exception
{
    public InvalidQuantityException(int quantity)
        : base($"количество должно быть положительным: {quantity}")
    {
    }
}
