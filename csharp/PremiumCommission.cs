using System;

namespace StockExchangeCSharp;

// Премиальный тариф: 0,1%, но не менее 1 руб.
public sealed class PremiumCommission : ICommissionPolicy
{
    private const double Rate = 0.001;
    private const double MinFee = 1.0;

    public string Name => "Премиальный (0,1%, не менее 1 руб.)";

    public double CommissionFor(double amount) => Math.Max(amount * Rate, MinFee);
}
