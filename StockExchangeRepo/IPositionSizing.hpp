#pragma once

#include <memory>
#include <string>

// Объект поведения: сколько акций трейдер берёт за одну покупку.
class IPositionSizing
{
public:
    virtual ~IPositionSizing() noexcept = default;

    virtual int Quantity(double balance, double price) const = 0;
    virtual std::string GetName() const = 0;
    virtual std::unique_ptr<IPositionSizing> Clone() const = 0; // трейдеры копируются
};
