#pragma once

#include <cstddef>
#include <vector>

// Вложенный объект акции: история цен.
// Нужен, чтобы показать поверхностное (общая история) и глубокое (своя история) копирование.
class PriceHistory {
private:
    std::vector<double> m_prices;

public:
    void Add(double price) { m_prices.push_back(price); }
    std::size_t Size() const { return m_prices.size(); }
    double Last() const { return m_prices.empty() ? 0.0 : m_prices.back(); }
};
