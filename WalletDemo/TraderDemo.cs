using TraderList = System.Collections.Generic.List<StockExchangeCSharp.BaseTrader>;
using static System.Console;

namespace StockExchangeCSharp;

public static class TraderDemo
{
    public static void Run()
    {
        WriteLine("\n=== LAB 4: trader hierarchy ===");
        var stock = new Stock("MSFT", 400.0);
        var desk = new TradeDesk();

        var traders = new TraderList
        {
            new CautiousTrader("Anna Smith", new Portfolio("Safe", 2000.0)),
            new AggressiveTrader("Bob Stone", new Portfolio("Risky", 2000.0))
        };

        foreach (BaseTrader trader in traders)
        {
            trader.RegisterAt(desk);
            trader.BuyIfGrowth(stock, 410.0, 1);
        }

        WriteLine("\n--- Shallow and deep copy ---");
        var original = new AggressiveTrader("Alex Brown", new Portfolio("Main", 2000.0));
        BaseTrader shallow = original.ShallowCopy();
        BaseTrader deep = original.DeepCopy();

        shallow.BuyIfGrowth(stock, 450.0, 2);
        WriteLine($"original: {original.Portfolio.GetShares("MSFT")} (changed by shallow copy)");
        WriteLine($"deep copy: {deep.Portfolio.GetShares("MSFT")}");

        WriteLine("\n--- Equals and GetHashCode ---");
        WriteLine($"original equals deep: {original.Equals(deep)}");
        WriteLine($"same reference: {ReferenceEquals(original, deep)}");
        WriteLine($"same hash: {original.GetHashCode() == deep.GetHashCode()}");

        WriteLine("\n--- Strings and static members ---");
        WriteLine($"Surname: {original.GetSurname()}");
        WriteLine($"Traders created: {BaseTrader.CreatedCount}");
    }
}
