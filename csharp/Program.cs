using System.Text;
using static System.Console;
using AssetList = System.Collections.Generic.List<StockExchangeCSharp.BaseAsset>;

namespace StockExchangeCSharp;

public static class Program
{
    public static void Main()
    {
        OutputEncoding = Encoding.UTF8;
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
