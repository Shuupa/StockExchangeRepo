#pragma once

#include "BaseAsset.hpp"
#include "ICommissionPolicy.hpp"
#include "ITradable.hpp"

#include <memory>
#include <string>
#include <string_view>

// Брокер не решает сам, как считать комиссию: это поручено объекту поведения.
class Broker
{
private:
    std::string m_name;
    std::unique_ptr<ICommissionPolicy> m_policy; // брокер владеет своим тарифом

public:
    Broker(std::string_view name, std::unique_ptr<ICommissionPolicy> policy);
    Broker(Broker&&) noexcept = default;
    Broker& operator=(Broker&&) noexcept = default;
    ~Broker() noexcept = default;

    // динамическое конфигурирование: тариф можно сменить во время работы
    void SetPolicy(std::unique_ptr<ICommissionPolicy> policy);

    std::string GetPolicyName() const;
    double CommissionFor(double amount) const;
    double TotalCost(const BaseAsset& asset, int quantity) const; // цена * количество + комиссия

    // Работает через интерфейс и не знает конкретных классов.
    // Если бумаг не хватает, покупает сколько есть в обращении.
    void ExecuteOrder(ITradable& asset, int quantity);
};
