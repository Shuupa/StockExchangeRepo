#pragma once

#include "IPositionSizing.hpp"
#include "Portfolio.hpp"
#include "Stock.hpp"

#include <memory>
#include <string>

class TradeDesk;

// Абстрактный трейдер. Копирование - глубокое (свой портфель),
// поверхностное разделение портфеля - через SharePortfolio().
class BaseTrader {
public:
    virtual ~BaseTrader() noexcept;

    // невиртуальный: раннее связывание (наследники его скрывают)
    std::string GetKind() const { return "трейдер"; }

    // динамическое конфигурирование
    void SetSizing(std::unique_ptr<IPositionSizing> sizing);
    std::string GetSizingName() const;
    // покупка: количество решает объект поведения
    void BuyBySizing(const Stock& stock, double forecastPrice);

    virtual bool ShouldBuy(double price, double forecastPrice) const = 0;
    virtual std::unique_ptr<BaseTrader> Clone() const = 0;
    virtual std::string Describe() const;

    void BuyIfGrowth(const Stock& stock, double forecastPrice, int quantity);
    void SellIfDrop(const Stock& stock, double forecastPrice, int quantity);

    void Rename(const std::string& newName);
    const std::string& GetName() const;
    std::string GetSurname() const;
    std::shared_ptr<Portfolio> SharePortfolio() const;
    void RegisterAt(TradeDesk& desk) const;

    static int GetCreatedCount();

protected:
    BaseTrader();
    BaseTrader(const std::string& name, std::shared_ptr<Portfolio> portfolio);
    BaseTrader(const BaseTrader& other);
    BaseTrader(BaseTrader&& other) noexcept;
    // protected: нельзя присвоить разные виды трейдеров через ссылку на базу (срезка)
    BaseTrader& operator=(const BaseTrader& other);
    BaseTrader& operator=(BaseTrader&& other) noexcept;

    // нужен только наследникам для описания
    int GetId() const;

private:
    static int createdCount;

    int id;
    std::string name;
    std::shared_ptr<Portfolio> portfolio;
    std::unique_ptr<IPositionSizing> sizing;
};
