namespace StockExchangeCSharp;

// Без комиссии (например, для сотрудников)
public sealed class NoCommission : ICommissionPolicy
{
    public string Name => "Без комиссии";

    public double CommissionFor(double amount) => 0.0;
}
