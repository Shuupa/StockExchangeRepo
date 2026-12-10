namespace StockExchangeCSharp;

// Интерфейс «бумагу можно купить и продать на бирже»
public interface ITradable
{
    void Buy(int quantity);   // купить: бумаг в обращении становится меньше
    void Sell(int quantity);  // продать: бумаги возвращаются в обращение
    int Available { get; }    // сколько бумаг можно купить сейчас
}
