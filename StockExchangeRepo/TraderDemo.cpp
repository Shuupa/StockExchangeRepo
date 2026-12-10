#include "TraderDemo.hpp"

#include "AggressiveTrader.hpp"
#include "CautiousTrader.hpp"
#include "TradeDesk.hpp"

#include <iostream>
#include <memory>
#include <utility>
#include <vector>

void runTraderDemo()
{
    std::cout << "\n=== ЛР 4: иерархия трейдеров ===\n";
    Stock stock("MSFT", 400.0);

    std::cout << "\n--- Полиморфизм и виртуальный деструктор ---\n";
    {
        std::vector<std::unique_ptr<BaseTrader>> traders;
        traders.push_back(std::make_unique<CautiousTrader>(
            "Анна Смирнова", std::make_shared<Portfolio>("Надёжный", 2000.0)));
        traders.push_back(std::make_unique<AggressiveTrader>(
            "Борис Каменев", std::make_shared<Portfolio>("Рискованный", 2000.0)));

        TradeDesk desk;
        for (const auto& trader : traders) {
            trader->RegisterAt(desk);
            trader->BuyIfGrowth(stock, 410.0, 1);
        }
        std::cout << "Выходим из блока...\n";
    }

    std::cout << "\n--- Поверхностная и глубокая копия ---\n";
    AggressiveTrader original("Алексей Буров", std::make_shared<Portfolio>("Основной", 2000.0));
    AggressiveTrader partner("Катерина Серова", original.SharePortfolio());
    AggressiveTrader deepCopy = original;
    std::unique_ptr<BaseTrader> clone = original.Clone();

    partner.BuyIfGrowth(stock, 450.0, 2);
    std::cout << "оригинал: " << original.SharePortfolio()->getShares("MSFT")
        << " (изменил партнёр)\n";
    std::cout << "глубокая копия: " << deepCopy.SharePortfolio()->getShares("MSFT") << '\n';
    std::cout << "клон: " << clone->SharePortfolio()->getShares("MSFT") << '\n';

    std::cout << "\n--- По умолчанию, перемещение, присваивание ---\n";
    CautiousTrader first;
    CautiousTrader second("Иван Петров", std::make_shared<Portfolio>("Второй", 100.0), 0.1);
    first = second;
    const CautiousTrader& same = first;
    first = same; // самоприсваивание
    CautiousTrader moved = std::move(second);
    std::cout << first.Describe() << '\n' << moved.Describe() << '\n';

    std::cout << "\n--- Строки и статические члены ---\n";
    std::cout << "Фамилия: " << original.GetSurname() << '\n';
    std::cout << "Имя совпадает с копией: " << (original.GetName() == deepCopy.GetName()) << '\n';
    std::cout << "Создано трейдеров: " << BaseTrader::GetCreatedCount() << '\n';
}
