using System;

namespace StockExchangeCSharp;

// Брокер не решает сам, как считать комиссию: это поручено объекту поведения
public class Broker
{
    private readonly string _name;
    private ICommissionPolicy _policy;

    public Broker(string name, ICommissionPolicy policy)
    {
        _name = name;
        _policy = policy ?? throw new ArgumentException("тариф не задан");
    }

    // динамическое конфигурирование: тариф можно сменить во время работы
    public ICommissionPolicy Policy
    {
        get => _policy;
        set => _policy = value ?? throw new ArgumentException("тариф не задан");
    }

    public double CommissionFor(double amount) => _policy.CommissionFor(amount);

    // цена * количество + комиссия
    public double TotalCost(BaseAsset asset, int quantity)
    {
        double amount = asset.Price * quantity;
        return amount + CommissionFor(amount);
    }

    // Работает через интерфейс и не знает конкретных классов.
    // Если бумаг не хватает, покупает сколько есть в обращении.
    public void ExecuteOrder(ITradable asset, int quantity)
    {
        try
        {
            asset.Buy(quantity);
        }
        catch (NotEnoughSharesException error)
        {
            // Здесь понятно, что делать: купить сколько есть
            Console.WriteLine($"{_name}: {error.Message}, покупаем доступное количество");
            if (error.Available > 0)
            {
                asset.Buy(error.Available);
            }
        }
    }
}
