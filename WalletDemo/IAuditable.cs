namespace StockExchangeCSharp;

// Контракт «по объекту можно составить строку аудита»
public interface IAuditable
{
    string AuditReport();
}
