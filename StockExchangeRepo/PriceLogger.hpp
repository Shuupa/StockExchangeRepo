#pragma once

#include "BaseAsset.hpp"

#include <iostream>

// Журнал цен. Ничего не хранит: получает объект по ссылке и сразу выводит.
class PriceLogger {
public:
    void Log(const BaseAsset& asset) const {
        std::cout << "[журнал цен] " << asset.GetTitle() << ": " << asset.GetPrice() << "\n";
    }
};
