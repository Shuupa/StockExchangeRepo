#pragma once

// Интерфейс «бумагу можно купить и продать на бирже».
// Только чисто виртуальные методы и виртуальный деструктор, полей нет.
class ITradable
{
public:
    virtual ~ITradable() noexcept = default;

    virtual void Buy(int quantity) = 0;     // купить: бумаг в обращении становится меньше
    virtual void Sell(int quantity) = 0;    // продать: бумаги возвращаются в обращение
    virtual int GetAvailable() const = 0;   // сколько бумаг можно купить сейчас
};
