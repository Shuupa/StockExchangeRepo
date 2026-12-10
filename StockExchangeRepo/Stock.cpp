#include "Stock.hpp"
#include "TradeExceptions.hpp"
#include <iostream>
#include <stdexcept>

int Stock::m_count = 0; // Инициализация статического поля

Stock::Stock(const std::string& ticker, const std::string& title, double price, int available)
    : BaseAsset(title, price), ITradable(), m_ticker(ticker), m_history(std::make_shared<PriceHistory>()),
      m_available(available)
{
    if (ticker.empty()) throw std::invalid_argument("Ticker cannot be empty");
    if (available < 0) throw std::invalid_argument("Available must not be negative");
    m_history->Add(price);
    m_count++;
    std::cout << "Stock(): " << m_ticker << "\n";
}

Stock::Stock(const std::string& ticker, double price)
    : Stock(ticker, ticker, price) {
}

Stock::Stock()
    : Stock("N/A", "Unknown", 1.0) {
    std::cout << "Stock() [по умолчанию]\n";
}

// Глубокая копия: копия получает собственный экземпляр истории
Stock::Stock(const Stock& other)
    : BaseAsset(other), ITradable(), m_ticker(other.m_ticker),
      m_history(other.m_history ? std::make_shared<PriceHistory>(*other.m_history) : nullptr),
      m_available(other.m_available)
{
    m_count++;
    std::cout << "Stock(const Stock&): " << m_ticker << "\n";
}

// Поверхностная копия: копия делит историю с оригиналом
Stock::Stock(const Stock& other, ShareHistory)
    : BaseAsset(other), ITradable(), m_ticker(other.m_ticker), m_history(other.m_history),
      m_available(other.m_available)
{
    m_count++;
    std::cout << "Stock(const Stock&, ShareHistory): " << m_ticker << "\n";
}

Stock::Stock(Stock&& other) noexcept
    : BaseAsset(std::move(other)), ITradable(), m_ticker(std::move(other.m_ticker)),
      m_history(std::move(other.m_history)), m_available(other.m_available)
{
    m_count++;
    std::cout << "Stock(Stock&&): " << m_ticker << "\n";
}

Stock& Stock::operator=(const Stock& other) {
    if (this == &other) {
        std::cout << "Stock::operator=: самоприсваивание, пропуск\n";
        return *this;
    }
    BaseAsset::operator=(other);
    m_ticker = other.m_ticker;
    m_history = other.m_history ? std::make_shared<PriceHistory>(*other.m_history) : nullptr;
    m_available = other.m_available;
    return *this;
}

Stock& Stock::operator=(Stock&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    BaseAsset::operator=(std::move(other));
    m_ticker = std::move(other.m_ticker);
    m_history = std::move(other.m_history);
    m_available = other.m_available;
    return *this;
}

Stock::~Stock() noexcept {
    m_count--;
    std::cout << "~Stock(): " << (m_ticker.empty() ? std::string("(перемещён)") : m_ticker) << "\n";
}

int Stock::GetStockCount() { return m_count; }

double Stock::GetDailyYield() const { return 2.0; }

std::string Stock::Describe() const {
    return BaseAsset::Describe() + " [Тикер: " + m_ticker + "]";
}

std::unique_ptr<BaseAsset> Stock::Clone() const {
    return std::make_unique<Stock>(*this);
}

void Stock::RecordPrice(double price) {
    SetPrice(price);
    if (!m_history) {
        m_history = std::make_shared<PriceHistory>();
    }
    m_history->Add(price);
}

std::size_t Stock::HistorySize() const {
    return m_history ? m_history->Size() : 0;
}

long Stock::HistoryUseCount() const {
    return m_history.use_count();
}

// Проверки идут до изменения состояния: при исключении объект остаётся прежним (строгая гарантия).
void Stock::Buy(int quantity) {
    CheckQuantity(quantity);
    if (quantity > m_available) {
        throw NotEnoughSharesException(GetTitle(), quantity, m_available);
    }
    m_available -= quantity;
    std::cout << "куплено " << quantity << " шт.: " << GetTitle() << ", осталось в обращении " << m_available << "\n";
}

void Stock::Sell(int quantity) {
    CheckQuantity(quantity);
    m_available += quantity;
    std::cout << "продано " << quantity << " шт.: " << GetTitle() << ", в обращении " << m_available << "\n";
}

int Stock::GetAvailable() const { return m_available; }
