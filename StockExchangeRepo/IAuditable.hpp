#pragma once

#include <string>

// Контракт «по объекту можно составить строку аудита».
class IAuditable
{
public:
    virtual ~IAuditable() noexcept = default;

    virtual std::string AuditReport() const = 0;
};
