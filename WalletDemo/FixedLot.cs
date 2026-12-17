namespace StockExchangeCSharp;

// Всегда одно и то же количество
public sealed class FixedLot : IPositionSizing
{
    private readonly int _lot;

    public FixedLot(int lot) =>
        _lot = lot > 0 ? lot : throw new ArgumentException("Размер лота должен быть положительным", nameof(lot));

    public string Name => $"фиксированный лот {_lot}";
    public int Quantity(double balance, double price) => _lot;
}
