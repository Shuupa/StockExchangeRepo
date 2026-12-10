#pragma once
#include "BaseAsset.hpp"
#include "ITradable.hpp"

class Bond final : public BaseAsset, public ITradable { // final запрещает наследование
private:
    double m_couponRate;
    int m_available; // облигаций в обращении (можно купить)

public:
    Bond(const std::string& title, double price, double couponRate, int available = 100);

    // Деструктор печатает сообщение, поэтому остальные четыре операции заданы явно.
    // Своей логики у них нет (Bond ресурсами не владеет) — берём то, что делает компилятор.
    Bond(const Bond& other) = default;
    Bond(Bond&& other) noexcept = default;
    Bond& operator=(const Bond& other) = default;
    Bond& operator=(Bond&& other) noexcept = default;
    ~Bond() noexcept override;

    double GetDailyYield() const override;
    std::string Describe() const override;

    // Клонирование
    std::unique_ptr<BaseAsset> Clone() const override;

    // ITradable
    void Buy(int quantity) override;
    void Sell(int quantity) override;
    int GetAvailable() const override;

    // скрывает BaseAsset::GetKind (не virtual): раннее связывание
    std::string GetKind() const { return "облигация"; }
};
