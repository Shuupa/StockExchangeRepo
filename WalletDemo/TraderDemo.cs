using TraderList = System.Collections.Generic.List<StockExchangeCSharp.BaseTrader>;
using static System.Console;

namespace StockExchangeCSharp;

public static class TraderDemo
{
    // Работает только через интерфейс: не знает, трейдер это или портфель
    private static void PrintAudit(IAuditable item) => WriteLine(item.AuditReport());

    public static void RunLab5()
    {
        WriteLine("\n=== ЛР 5: трейдеры ===");
        var stock = new Stock("MSFT", 400.0);
        var portfolio = new Portfolio("Учебный", 2000.0);
        var cautious = new CautiousTrader("Анна Смирнова", portfolio);
        var aggressive = new AggressiveTrader("Борис Каменев", new Portfolio("Рискованный", 1000.0));

        WriteLine("\n--- Интерфейс IAuditable ---");
        PrintAudit(cautious);
        PrintAudit(portfolio);

        WriteLine("\n--- Раннее (new) и позднее (override) связывание ---");
        var traders = new TraderList { cautious, aggressive };
        foreach (BaseTrader trader in traders)
        {
            WriteLine($"GetKind() [раннее]: {trader.GetKind()} | Describe() [позднее]: {trader.Describe()}");
        }
        WriteLine($"Через CautiousTrader: {cautious.GetKind()}");

        WriteLine("\n--- Проверка типа: is и as ---");
        foreach (BaseTrader trader in traders)
        {
            if (trader is IAuditable auditable)
                PrintAudit(auditable);
            else
                WriteLine($"{trader.Name}: аудит не предусмотрен");
        }
        IAuditable? maybe = aggressive as BaseTrader as IAuditable;
        WriteLine($"aggressive as IAuditable: {(maybe is null ? "null" : "объект")}");

        WriteLine("\n--- IComparable<Portfolio>: по названию ---");
        var portfolios = new List<Portfolio> { portfolio, aggressive.Portfolio };
        portfolios.Sort();
        portfolios.ForEach(PrintAudit);

        WriteLine("\n--- Конфигурирование: стратегия размера покупки ---");
        WriteLine($"Стратегия: {cautious.Sizing.Name}");
        cautious.BuyBySizing(stock, 450.0);
        cautious.Sizing = new BalanceShare(50);
        WriteLine($"Стратегия: {cautious.Sizing.Name}");
        cautious.BuyBySizing(stock, 450.0);

        WriteLine("\n--- Исключения и finally ---");
        aggressive.Sizing = new FixedLot(10);
        aggressive.BuyBySizing(stock, 450.0); // перехватывается внутри трейдера

        TrySell(portfolio, stock, 100); // отказ
        TrySell(portfolio, stock, 1);   // успех
    }

    private static void TrySell(Portfolio portfolio, Stock stock, int quantity)
    {
        try
        {
            portfolio.SellStock(stock, quantity);
        }
        catch (NotEnoughHoldingsException error)
        {
            WriteLine($"Отказ: {error.Message}");
        }
        finally
        {
            WriteLine("[журнал] попытка продажи зафиксирована"); // при любом исходе
        }
    }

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
