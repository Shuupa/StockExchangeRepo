using TraderList = System.Collections.Generic.List<StockExchangeCSharp.BaseTrader>;
using static System.Console;

namespace StockExchangeCSharp;

public static class TraderDemo
{
    public static void Run()
    {
        WriteLine("\n=== ЛР 4: иерархия трейдеров ===");
        var stock = new Stock("MSFT", 400.0);
        var desk = new TradeDesk();

        var traders = new TraderList
        {
            new CautiousTrader("Анна Смирнова", new Portfolio("Надёжный", 2000.0)),
            new AggressiveTrader("Борис Каменев", new Portfolio("Рискованный", 2000.0))
        };

        foreach (BaseTrader trader in traders)
        {
            trader.RegisterAt(desk);
            trader.BuyIfGrowth(stock, 410.0, 1);
        }

        WriteLine("\n--- Поверхностная и глубокая копия ---");
        var original = new AggressiveTrader("Алексей Буров", new Portfolio("Основной", 2000.0));
        BaseTrader shallow = original.ShallowCopy();
        BaseTrader deep = original.DeepCopy();

        shallow.BuyIfGrowth(stock, 450.0, 2);
        WriteLine($"оригинал: {original.Portfolio.GetShares("MSFT")} (изменила поверхностная копия)");
        WriteLine($"глубокая копия: {deep.Portfolio.GetShares("MSFT")}");

        WriteLine("\n--- Equals и GetHashCode ---");
        WriteLine($"оригинал равен копии: {original.Equals(deep)}");
        WriteLine($"это один объект: {ReferenceEquals(original, deep)}");
        WriteLine($"хеши совпадают: {original.GetHashCode() == deep.GetHashCode()}");

        WriteLine("\n--- Строки и статические члены ---");
        WriteLine($"Фамилия: {original.GetSurname()}");
        WriteLine($"Создано трейдеров: {BaseTrader.CreatedCount}");
    }
}
