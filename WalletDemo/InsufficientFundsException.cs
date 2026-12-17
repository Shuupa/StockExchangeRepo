namespace StockExchangeCSharp;

// Денег в кошельке меньше, чем нужно для операции
public class InsufficientFundsException : Exception
{
    public double Available { get; }

    public InsufficientFundsException(double requested, double available)
        : base($"недостаточно денег: нужно {requested}, есть {available}")
    {
        Available = available;
    }
}
