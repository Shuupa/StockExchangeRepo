#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

// Ошибка времени работы: бумаг в обращении меньше, чем просят купить.
class NotEnoughSharesException : public std::runtime_error
{
private:
    int m_available;

public:
    NotEnoughSharesException(std::string_view title, int requested, int available)
        : std::runtime_error{ "недостаточно бумаг «" + std::string(title) + "»: запрошено "
                              + std::to_string(requested) + ", в обращении "
                              + std::to_string(available) }
        , m_available{ available }
    {}

    int GetAvailable() const noexcept { return m_available; }
};

// Нарушение, которого в правильной программе быть не должно: количество не положительное.
class InvalidQuantityException : public std::logic_error
{
public:
    explicit InvalidQuantityException(int quantity)
        : std::logic_error{ "количество должно быть положительным: " + std::to_string(quantity) }
    {}
};

inline void CheckQuantity(int quantity)
{
    if (quantity <= 0)
    {
        throw InvalidQuantityException{ quantity };
    }
}
