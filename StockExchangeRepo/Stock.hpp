#pragma once
#include "BaseAsset.hpp"
#include "ITradable.hpp"
#include "PriceHistory.hpp"
#include <string>
#include <memory>
#include <iostream>

class Stock : public BaseAsset, public ITradable {
private:
    std::string m_ticker;
    std::shared_ptr<PriceHistory> m_history; // вложенный объект: у копий он либо общий, либо свой
    int m_available;                         // бумаг в обращении (можно купить)
    static int m_count;                      // сколько акций существует сейчас

public:
    // Тег: «копия делит историю цен с оригиналом» (поверхностное копирование)
    struct ShareHistory {};

    Stock();                                                                  // по умолчанию
    Stock(const std::string& ticker, const std::string& title, double price, int available = 100); // с параметрами
    Stock(const std::string& ticker, double price);                           // для старого кода
    Stock(const Stock& other);                      // копирования: глубокая копия истории
    Stock(const Stock& other, ShareHistory);        // поверхностная копия: история общая
    Stock(Stock&& other) noexcept;                  // перемещения
    Stock& operator=(const Stock& other);
    Stock& operator=(Stock&& other) noexcept;
    ~Stock() noexcept override;

    static int GetStockCount();

    // ITradable
    void Buy(int quantity) override;
    void Sell(int quantity) override;
    int GetAvailable() const override;

    // скрывает BaseAsset::GetKind (не virtual): раннее связывание
    std::string GetKind() const { return "акция"; }

    double GetDailyYield() const override;
    std::string Describe() const override;

    // Клонирование (глубокое)
    std::unique_ptr<BaseAsset> Clone() const override;

    // История цен
    void RecordPrice(double price);
    std::size_t HistorySize() const;
    long HistoryUseCount() const;

    // --- Обертки для старых классов ---
    std::string getTicker() const { return m_ticker; }
    double getPrice() const { return GetPrice(); }
    void printInfo() const { std::cout << Describe() << "\n"; }
    void setPrice(double newPrice) { SetPrice(newPrice); }
};
