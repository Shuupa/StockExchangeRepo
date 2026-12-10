#pragma once

#include "BaseTrader.hpp"

#include <iostream>

// Получает текущий объект трейдера через *this
class TradeDesk {
public:
    void Accept(const BaseTrader& trader)
    {
        std::cout << "Desk accepted: " << trader.Describe() << '\n';
    }
};
