using System.Text;
using static System.Console;
using AssetList = System.Collections.Generic.List<StockExchangeCSharp.BaseAsset>;

namespace StockExchangeCSharp;

public static class Program
{
    public static void Main()
    {
        OutputEncoding = Encoding.UTF8;
        RunLab5();
        WriteLine();
        RunLab4();
    }

    // Один и тот же объект, два взгляда: как BaseAsset и как ITradable
    private static void ShowBothViews(BaseAsset asset, ITradable tradable)
    {
        WriteLine($"через BaseAsset: {asset.Describe()}");
        WriteLine($"через ITradable: в обращении {tradable.Available} шт.");
    }

    // Раннее связывание: GetKind() не virtual, выбирается по типу переменной (BaseAsset).
    // Позднее связывание: Describe() переопределён (override), выбирается по настоящему типу.
    private static void ShowBinding(BaseAsset asset)
    {
        WriteLine($"GetKind() [раннее]: {asset.GetKind()} | Describe() [позднее]: {asset.Describe()}");
    }

    // Проверка типа во время выполнения: купить можно только то, что реализует ITradable
    private static void TryTrade(BaseAsset asset, int quantity)
    {
        if (asset is ITradable tradable)
        {
            tradable.Buy(quantity);
        }
        else
        {
            WriteLine($"{asset.Title}: индекс нельзя купить напрямую");
        }
    }

    private static void RunLab5()
    {
        WriteLine("ЛАБОРАТОРНАЯ 5: ПОЛИМОРФИЗМ (C#)\n");

        WriteLine("1. Интерфейс ITradable: Broker работает через него и не знает классов");
        Stock apple = new Stock("AAPL", "Apple Inc.", 230.0, 100);
        Bond treasury = new Bond("US Treasury", 1000.0, 5.0, 10);
        MarketIndex index = new MarketIndex("S&P 500", 5000.0);
        Broker broker = new Broker("Брокер", new StandardCommission()); // статическое конфигурирование
        broker.ExecuteOrder(apple, 10);
        broker.ExecuteOrder(treasury, 3);

        WriteLine("\n2. Класс наследует BaseAsset и реализует ITradable");
        ShowBothViews(apple, apple);

        WriteLine("\n3. Раннее и позднее связывание (в C#: new против override)");
        var fund = new AssetList
        {
            new Stock("MSFT", "Microsoft", 420.0, 50),
            new Bond("Corporate Bond", 500.0, 8.5, 20),
            new MarketIndex("IMOEX", 3000.0)
        };
        foreach (BaseAsset asset in fund)
        {
            ShowBinding(asset);
        }
        WriteLine($"Для сравнения: apple.GetKind() через Stock: {apple.GetKind()}");

        WriteLine("\n4. Проверка типа: is и as");
        foreach (BaseAsset asset in fund)
        {
            TryTrade(asset, 5);
        }
        ITradable? maybe = (BaseAsset)index as ITradable; // sealed-класс без интерфейса напрямую привести нельзя
        WriteLine($"index as ITradable: {(maybe is null ? "null" : "объект")}");

        WriteLine("\n5. Стандартный интерфейс IComparable<Stock>: порядок по тикеру");
        var stocks = new List<Stock>
        {
            apple,
            new Stock("MSFT", "Microsoft", 420.0),
            new Stock("AMZN", "Amazon", 190.0)
        };
        stocks.Sort();
        WriteLine("После Sort(): " + string.Join(", ", stocks.Select(s => s.Ticker)));

        WriteLine("\n6. Конфигурирование: объект поведения задаёт правило комиссии");
        foreach (ICommissionPolicy policy in new ICommissionPolicy[]
                 { new StandardCommission(), new PremiumCommission(), new NoCommission() })
        {
            broker.Policy = policy; // динамическое: тариф меняется во время работы
            WriteLine($"Тариф «{broker.Policy.Name}»: 10 x AAPL = {broker.TotalCost(apple, 10):F2}");
        }

        WriteLine("\n7. Исключения");
        WriteLine("а) бумаг не хватает: исключение перехватывает брокер");
        broker.ExecuteOrder(treasury, 50);

        WriteLine("б) бумаг больше нет: исключение перехватывает вызывающий код");
        try
        {
            treasury.Buy(1);
        }
        catch (NotEnoughSharesException error)
        {
            WriteLine($"Отказ: {error.Message}");
        }
        finally
        {
            WriteLine("[журнал] попытка сделки зафиксирована"); // выполняется при любом исходе
        }

        WriteLine("в) нарушение правила (количество <= 0)");
        try
        {
            apple.Sell(-5);
        }
        catch (InvalidQuantityException error)
        {
            WriteLine($"Нарушение правила: {error.Message}");
        }
        finally
        {
            WriteLine("[журнал] попытка сделки зафиксирована");
        }
        WriteLine($"AAPL в обращении после неудачной операции: {apple.Available} (не изменилось)");

        WriteLine("г) успешная продажа: finally выполняется и после успеха");
        try
        {
            apple.Sell(5);
        }
        finally
        {
            WriteLine("[журнал] попытка сделки зафиксирована");
        }

        WriteLine("д) брокер без тарифа");
        try
        {
            Broker withoutPolicy = new Broker("Без тарифа", null!);
            WriteLine(withoutPolicy.Policy.Name);
        }
        catch (ArgumentException error)
        {
            WriteLine($"Ошибка: {error.Message}");
        }
    }

    private static void RunLab4()
    {
        WriteLine("ЛАБОРАТОРНАЯ 4: НАСЛЕДОВАНИЕ (C#)\n");

        // 1. Конструкторы и порядок их вызова
        WriteLine("1. Создание объектов");
        Stock apple = new Stock("AAPL", "Apple Inc.", 230.0);
        Bond bond = new Bond("US Treasury", 1000.0, 5.0);
        WriteLine($"Всего акций создано: {Stock.GetStockCount()}\n");

        // 2. Полиморфизм и виртуальный Clone()
        WriteLine("2. Полиморфизм (BaseAsset)");
        var assets = new AssetList { apple, bond };
        foreach (BaseAsset asset in assets)
        {
            WriteLine(asset.Describe());
        }
        BaseAsset cloned = apple.Clone();
        WriteLine($"Клон через Clone(): {cloned.Describe()}\n");

        // 3. Поверхностная и глубокая копия
        WriteLine("3. Поверхностное и глубокое копирование (вложенный объект — история цен)");
        Stock original = new Stock("SBER", "Sberbank", 300.0);
        original.RecordPrice(305.0);
        WriteLine($"Оригинал: записей в истории {original.History.Count}");

        Stock deep = new Stock(original); // конструктор копирования — глубокая копия
        deep.RecordPrice(350.0);
        WriteLine($"После deep.RecordPrice(): оригинал {original.History.Count}, " +
                  $"копия {deep.History.Count} (оригинал не изменился)");

        Stock shallow = original.ShallowCopy(); // MemberwiseClone — поверхностная копия
        shallow.RecordPrice(310.0);
        WriteLine($"После shallow.RecordPrice(): оригинал {original.History.Count}, " +
                  $"копия {shallow.History.Count} (оригинал изменился)");
        WriteLine($"История общая (одна и та же ссылка): {ReferenceEquals(original.History, shallow.History)}\n");

        // 4. Equals и GetHashCode
        WriteLine("4. Сравнение по содержимому");
        Stock twin = new Stock("AAPL", "Apple Inc.", 230.0);
        WriteLine($"apple.Equals(twin) (по тикеру): {apple.Equals(twin)}");
        WriteLine($"Хэш-коды совпадают: {apple.GetHashCode() == twin.GetHashCode()}\n");

        // 5. this: цепочка вызовов
        WriteLine("5. this: цепочка вызовов");
        Stock chain = new Stock("SBER", "Sberbank", 300.0);
        chain.SetPrice(310.0).SetPrice(320.0);
        WriteLine($"Цена после цепочки: {chain.Price}\n");

        // 6. Строки
        WriteLine("6. Строки");
        string label = apple.Ticker + ": " + apple.Title; // конкатенация
        WriteLine($"Строка: {label}");
        WriteLine($"Длина: {label.Length}");
        int colon = label.IndexOf(':'); // поиск
        WriteLine($"Позиция ':' = {colon}, поиск 'Inc': {label.IndexOf("Inc")}");
        WriteLine($"Тикер из строки (Substring): {label.Substring(0, colon)}"); // подстрока
        WriteLine($"Сравнение: тикер == \"AAPL\": {apple.Ticker == "AAPL"}, " +
                  (string.Compare(apple.Ticker, "MSFT", StringComparison.Ordinal) < 0
                      ? "AAPL раньше MSFT" : "AAPL позже MSFT")); // сравнение
    }
}
