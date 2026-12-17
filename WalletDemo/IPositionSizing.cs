namespace StockExchangeCSharp;

// Объект поведения: сколько акций трейдер берёт за одну покупку
public interface IPositionSizing
{
    string Name { get; }
    int Quantity(double balance, double price);
}
