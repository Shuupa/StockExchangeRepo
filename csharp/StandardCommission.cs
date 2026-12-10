namespace StockExchangeCSharp;

// Стандартный тариф: 0,5% от суммы сделки
public sealed class StandardCommission : ICommissionPolicy
{
    private const double Rate = 0.005;

    public string Name => "Стандартный (0,5%)";

    public double CommissionFor(double amount) => amount * Rate;
}
