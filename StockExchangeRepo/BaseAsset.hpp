#pragma once
#include <string>
#include <memory>
#include <iostream>

class PriceLogger;

class BaseAsset {
private:
    std::string m_title;
    double m_price;

protected:
    std::string Header() const;

public:
    BaseAsset(const std::string& title, double price);
    BaseAsset(const BaseAsset& other);
    BaseAsset(BaseAsset&& other) noexcept;

    // Присваивание: копирующее и перемещающее (проверка this)
    BaseAsset& operator=(const BaseAsset& other);
    BaseAsset& operator=(BaseAsset&& other) noexcept;

    virtual ~BaseAsset() noexcept; // Виртуальный деструктор

    virtual double GetDailyYield() const = 0;

    // Клонирование (глубокая копия, тип наследника сохраняется)
    virtual std::unique_ptr<BaseAsset> Clone() const = 0;

    virtual std::string Describe() const;

    // Невиртуальный: выбирается при компиляции по типу указателя или ссылки (раннее связывание)
    std::string GetKind() const { return "актив"; }

    std::string GetTitle() const { return m_title; }
    double GetPrice() const { return m_price; }

    // this: возврат *this позволяет строить цепочки вызовов
    BaseAsset& SetPrice(double newPrice);

    // this: передача текущего объекта другому объекту
    void ReportTo(PriceLogger& logger) const;
};
