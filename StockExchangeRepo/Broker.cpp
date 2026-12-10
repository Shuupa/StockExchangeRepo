#include "Broker.hpp"
#include "TradeExceptions.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

Broker::Broker(std::string_view name, std::unique_ptr<ICommissionPolicy> policy)
    : m_name{ name }
    , m_policy{ std::move(policy) }
{
    if (!m_policy)
    {
        throw std::invalid_argument{ "Broker: тариф не задан" };
    }
}

void Broker::SetPolicy(std::unique_ptr<ICommissionPolicy> policy)
{
    if (!policy)
    {
        throw std::invalid_argument{ "Broker: тариф не задан" };
    }
    m_policy = std::move(policy);
}

std::string Broker::GetPolicyName() const
{
    return m_policy->GetName();
}

double Broker::CommissionFor(double amount) const
{
    return m_policy->CommissionFor(amount);
}

double Broker::TotalCost(const BaseAsset& asset, int quantity) const
{
    const double amount = asset.GetPrice() * quantity;
    return amount + CommissionFor(amount);
}

void Broker::ExecuteOrder(ITradable& asset, int quantity)
{
    try
    {
        asset.Buy(quantity);
    }
    catch (const NotEnoughSharesException& error)
    {
        // Здесь понятно, что делать: купить сколько есть
        std::cout << m_name << ": " << error.what() << ", покупаем доступное количество\n";
        if (error.GetAvailable() > 0)
        {
            asset.Buy(error.GetAvailable());
        }
    }
}
