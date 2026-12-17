namespace StockExchangeCSharp;

// Покупка на заданную долю свободных денег
public sealed class BalanceShare : IPositionSizing
{
    private readonly int _percent;

    public BalanceShare(int percent) =>
        _percent = percent is > 0 and <= 100
            ? percent
            : throw new ArgumentException("Доля должна быть от 1 до 100%", nameof(percent));

    public string Name => $"{_percent}% баланса";
    public int Quantity(double balance, double price) => (int)(balance * _percent / 100.0 / price);
}
