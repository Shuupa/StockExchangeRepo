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
    std::cout << "\n=== LAB 4: trader hierarchy ===\n";
    Stock stock("MSFT", 400.0);

    std::cout << "\n--- Polymorphism and virtual destructor ---\n";
    {
        std::vector<std::unique_ptr<BaseTrader>> traders;
        traders.push_back(std::make_unique<CautiousTrader>(
            "Anna Smith", std::make_shared<Portfolio>("Safe", 2000.0)));
        traders.push_back(std::make_unique<AggressiveTrader>(
            "Bob Stone", std::make_shared<Portfolio>("Risky", 2000.0)));

        TradeDesk desk;
        for (const auto& trader : traders) {
            trader->RegisterAt(desk);
            trader->BuyIfGrowth(stock, 410.0, 1);
        }
        std::cout << "Leaving block...\n";
    }

    std::cout << "\n--- Shallow and deep copy ---\n";
    AggressiveTrader original("Alex Brown", std::make_shared<Portfolio>("Main", 2000.0));
    AggressiveTrader partner("Kate Gray", original.SharePortfolio());
    AggressiveTrader deepCopy = original;
    std::unique_ptr<BaseTrader> clone = original.Clone();

    partner.BuyIfGrowth(stock, 450.0, 2);
    std::cout << "original: " << original.SharePortfolio()->getShares("MSFT")
        << " (changed by partner)\n";
    std::cout << "deep copy: " << deepCopy.SharePortfolio()->getShares("MSFT") << '\n';
    std::cout << "clone: " << clone->SharePortfolio()->getShares("MSFT") << '\n';

    std::cout << "\n--- Default, move, assignment ---\n";
    CautiousTrader first;
    CautiousTrader second("Ivan Petrov", std::make_shared<Portfolio>("Second", 100.0), 0.1);
    first = second;
    const CautiousTrader& same = first;
    first = same; // самоприсваивание
    CautiousTrader moved = std::move(second);
    std::cout << first.Describe() << '\n' << moved.Describe() << '\n';

    std::cout << "\n--- Strings and static members ---\n";
    std::cout << "Surname: " << original.GetSurname() << '\n';
    std::cout << "Same name as copy: " << (original.GetName() == deepCopy.GetName()) << '\n';
    std::cout << "Traders created: " << BaseTrader::GetCreatedCount() << '\n';
}
