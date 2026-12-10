namespace StockExchangeCSharp;

// Объект поведения: правило расчёта комиссии брокера
public interface ICommissionPolicy
{
    string Name { get; }
    double CommissionFor(double amount);
}
