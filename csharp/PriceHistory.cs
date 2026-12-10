using System.Collections.Generic;

namespace StockExchangeCSharp;

// Вложенный объект акции: история цен.
// Нужен, чтобы показать поверхностное (общая история) и глубокое (своя история) копирование.
public sealed class PriceHistory
{
    private readonly List<double> _prices;

    public PriceHistory() => _prices = new List<double>();

    // Копирующий конструктор: новый список с теми же значениями
    public PriceHistory(PriceHistory other) => _prices = new List<double>(other._prices);

    public int Count => _prices.Count;

    public void Add(double price) => _prices.Add(price);
}
