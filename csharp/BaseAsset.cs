using System;

namespace StockExchangeCSharp;

public abstract class BaseAsset
{
    public string Title { get; }
    public double Price { get; protected set; }

    // Конструктор с параметрами
    protected BaseAsset(string title, double price)
    {
        if (string.IsNullOrWhiteSpace(title)) throw new ArgumentException("Title cannot be empty");
        if (!double.IsFinite(price) || price <= 0.0) throw new ArgumentException("Price must be positive");
        Title = title;
        Price = price;
        Console.WriteLine($"BaseAsset(): {Title}");
    }

    // Конструктор копирования
    protected BaseAsset(BaseAsset other)
    {
        Title = other.Title;
        Price = other.Price;
        Console.WriteLine($"BaseAsset(BaseAsset): {Title}");
    }

    // Абстрактные методы
    public abstract double GetDailyYield();
    public abstract BaseAsset Clone(); // глубокая копия, тип наследника сохраняется

    // Виртуальный метод
    public virtual string Describe() => $"{Title} (цена: {Price:F2}), доходность: {GetDailyYield():F2}%";

    // Не virtual: выбирается при компиляции по типу переменной (раннее связывание)
    public string GetKind() => "актив";

    // Защищенный метод (protected)
    protected string Header() => Title;

    // this: возврат this позволяет строить цепочки вызовов
    public BaseAsset SetPrice(double newPrice)
    {
        if (!double.IsFinite(newPrice) || newPrice <= 0.0) throw new ArgumentException("Price must be positive");
        Price = newPrice;
        return this;
    }
}
