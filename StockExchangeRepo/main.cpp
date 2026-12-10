#include "Stock.hpp"
#include "Bond.hpp"
#include "ForecastModel.hpp"
#include "StockExchange.hpp"
#include "PriceLogger.hpp"
#include "Wallet.hpp"
#include "Portfolio.hpp"
#include "Trader.hpp"

#include <vector>
#include <iostream>
#include <stdexcept>
#include <memory>
#include <string>
#include <utility>
#include <clocale>

// ===============================================================
// ������������ ��� �� 4 (������������)
// ===============================================================
void runLab4Demo()
{
    std::cout << "������������ 4: ������������\n";

    std::cout << "\n1. ������������: �� ���������, � �����������, �����������, �����������\n";
    Stock empty;                              // �� ���������
    Stock apple("AAPL", "Apple Inc.", 230.0); // � �����������: ������� BaseAsset(), ����� Stock()
    Bond govBond("US Treasury", 1000.0, 5.0);
    Stock copied = apple;            // �����������
    Stock moved = std::move(copied); // �����������
    std::cout << "������ ���������� �����: " << Stock::GetStockCount() << "\n";

    std::cout << "\n2. ����������� � ����������� ����������\n";
    {
        std::vector<std::unique_ptr<BaseAsset>> assets;
        assets.push_back(std::make_unique<Stock>("MSFT", "Microsoft", 420.0));
        assets.push_back(std::make_unique<Bond>("Corporate Bond", 500.0, 8.5));

        for (const auto &asset : assets)
        {
            std::cout << asset->Describe() << "\n";
        }
        std::cout << "����� �� ����� (����������� �����������: ������� ���������, ����� ����):\n";
    }

    std::cout << "\n3. ������������� � �������� ����������� (��������� ������ � ������� ���)\n";
    Stock original("SBER", "Sberbank", 300.0);
    original.RecordPrice(305.0);
    std::cout << "��������: ������� � ������� " << original.HistorySize() << "\n";

    Stock deepCopy = original; // ����������� ����������� � �������� �����
    deepCopy.RecordPrice(350.0);
    std::cout << "����� deepCopy.RecordPrice(): �������� " << original.HistorySize()
              << ", ����� " << deepCopy.HistorySize() << " (�������� �� ���������)\n";

    Stock shallowCopy(original, Stock::ShareHistory{}); // ������������� ����� � ������� �����
    shallowCopy.RecordPrice(310.0);
    std::cout << "����� shallowCopy.RecordPrice(): �������� " << original.HistorySize()
              << ", ����� " << shallowCopy.HistorySize() << " (�������� ���������)\n";
    std::cout << "���������� ����� ������� (use_count): " << original.HistoryUseCount() << "\n";

    std::unique_ptr<BaseAsset> cloned = original.Clone(); // ����������� Clone() � �������� �����
    std::cout << "���� ����� Clone(): " << cloned->Describe() << "\n";

    std::cout << "\n4. this: ������������, ������� �������, �������� ������� ������� �������\n";
    Stock a("A", "Company A", 100.0);
    Stock b("B", "Company B", 200.0);
    a = b;
    std::cout << "a ����� a = b: " << a.Describe() << "\n";
    a = a;
    std::cout << "a ����� a = a: " << a.Describe() << " (���������)\n";
    a.SetPrice(110.0).SetPrice(120.0); // ������ SetPrice ���������� *this
    std::cout << "a ����� ������� SetPrice: " << a.Describe() << "\n";
    PriceLogger logger;
    a.ReportTo(logger); // ������ ReportTo ������ ������� ���� (*this) �������

    std::cout << "\n5. ������ �� ��������\n";
    const std::string label = apple.getTicker() + ": " + apple.GetTitle(); // ������������
    std::cout << "������: " << label << "\n";
    std::cout << "�����: " << label.length() << "\n";
    const std::size_t colon = label.find(':'); // �����
    std::cout << "������� ':' = " << colon << ", ����� 'Inc': " << label.find("Inc") << "\n";
    std::cout << "����� �� ������ (substr): " << label.substr(0, colon) << "\n"; // ���������
    std::cout << "���������: ����� == \"AAPL\": " << (apple.getTicker() == "AAPL")
              << ", " << (apple.getTicker().compare("MSFT") < 0 ? "AAPL ������ MSFT" : "AAPL ����� MSFT")
              << "\n"; // ���������

    std::cout << "\n����� ������������ �� 4 (������ ������������ ��������� �������):\n";
}

// ===============================================================
// PART 1. Shuupa's classes
// ===============================================================

// ������� ������ �� ������� � ����� � �� ���������: ������ � ��������� ���������.
void showStock(const Stock &stock)
{
    stock.printInfo();
}

void runFriendPart()
{
    std::cout << "1. Object created by make_shared, passed to a function by reference\n";
    auto apple = std::make_shared<Stock>("AAPL", 230.0);
    showStock(*apple);
    std::cout << "use_count: " << apple.use_count() << '\n';

    std::cout << "\n2. Aggregation: ForecastModel observes Stock through weak_ptr\n";
    ForecastModel independentModel(apple);
    independentModel.printForecast(5.0);
    std::cout << "use_count after model creation: " << apple.use_count() << " (weak_ptr does not own)\n";

    std::cout << "\n3. Composition and object lifetime\n";
    {
        StockExchange exchange("NYSE", apple);
        exchange.printInfo();
        exchange.showForecast(-2.0);
        std::cout << "Leaving exchange scope...\n";
    }
    std::cout << "Stock still exists after exchange destruction:\n";
    apple->printInfo();

    std::cout << "\n4. Validation rules\n";
    try
    {
        apple->setPrice(-10.0);
    }
    catch (const std::invalid_argument &error)
    {
        std::cout << "Price validation error: " << error.what() << '\n';
    }
    try
    {
        independentModel.printForecast(-100.0);
    }
    catch (const std::invalid_argument &error)
    {
        std::cout << "Forecast validation error: " << error.what() << '\n';
    }

    std::cout << "\n5. unique_ptr: dynamic object, ownership transfer\n";
    {
        auto dynamicStock = std::make_unique<Stock>("TSLA", 250.0);
        dynamicStock->printInfo();
    }
    std::cout << "TSLA destroyed (unique_ptr out of scope)\n";

    auto novelty = std::make_unique<Stock>("NVDA", 135.0);
    auto anotherOwner = std::move(novelty);
    if (!novelty)
    {
        std::cout << "Original pointer is empty after move\n";
    }
    anotherOwner->printInfo();

    std::cout << "\n6. Dynamic array of objects (vector)\n";
    std::vector<std::unique_ptr<Stock>> stockArray;
    stockArray.push_back(std::make_unique<Stock>("MSFT", 420.0));
    stockArray.push_back(std::make_unique<Stock>("NVDA", 135.0));
    for (const auto &s : stockArray)
    {
        s->printInfo();
    }

    std::cout << "\n7. unique_ptr: array of dynamic objects\n";
    std::unique_ptr<Stock> shelf[2];
    shelf[0] = std::make_unique<Stock>("AMZN", 190.0);
    shelf[1] = std::make_unique<Stock>("GOOGL", 175.0);
    for (int i = 0; i < 2; ++i)
    {
        shelf[i]->printInfo();
    }

    std::cout << "\n8. shared_ptr: multiple owners\n";
    auto first = std::make_shared<Stock>("SBER", 300.0);
    std::cout << "use_count: " << first.use_count() << '\n';
    {
        auto second = first;
        std::cout << "use_count after copy: " << first.use_count() << '\n';
    }
    std::cout << "use_count after scope: " << first.use_count() << '\n';

    std::cout << "\n9. weak_ptr: observer\n";
    std::weak_ptr<Stock> weakWatcher = first;
    ForecastModel observer(first); // ������ ������ ������ weak_ptr
    std::cout << "weak expired? " << weakWatcher.expired() << '\n';
    if (auto locked = weakWatcher.lock())
    {
        std::cout << "Still alive: ";
        locked->printInfo();
    }
    observer.printForecast(10.0);
    first.reset();
    std::cout << "After reset, weak expired? " << weakWatcher.expired() << '\n';
    if (auto locked = weakWatcher.lock())
    {
        std::cout << "Still alive: ";
        locked->printInfo();
    }
    else
    {
        std::cout << "Object is destroyed\n";
    }
    try
    {
        observer.printForecast(10.0);
    }
    catch (const std::runtime_error &error)
    {
        std::cout << "Forecast error: " << error.what() << '\n';
    }
    std::cout << "End of part 1\n";
}

// ===============================================================
// PART 2. My classes
// ===============================================================
// ������ ��� �������� �������: ������� ��������� �� ������� � ������ ����� �� ���������.
void topUp(Wallet &target, double amount)
{
    target.deposit(amount);
    target.printInfo();
}

void runMyPart()
{
    std::cout << "=== 1. Object, reference and observer ===\n";

    auto wallet = std::make_shared<Wallet>(500.0);

    // ������ Wallet* walletPointer: ������ ���������, ��������� �� �������
    std::weak_ptr<Wallet> walletObserver = wallet;

    // ������ Wallet& walletReference: ������ �������� �������
    topUp(*wallet, 100.0);

    if (auto locked = walletObserver.lock())
    {
        std::cout << "Observer sees the wallet: ";
        locked->printInfo();
    }

    std::cout << "\n=== 2. Stock and forecast (Shuupa's classes) ===\n";

    auto microsoftPtr = std::make_shared<Stock>("MSFT", 400.0);
    Stock &microsoft = *microsoftPtr;
    ForecastModel model(microsoftPtr);

    const double forecast = model.predictPrice(10.0);
    model.printForecast(10.0);

    std::cout << "\n=== 3. Composition: Portfolio owns Wallet ===\n";

    {
        Portfolio temporaryPortfolio("Temporary", 1000.0);
        temporaryPortfolio.buyStock(microsoft, 2);
        temporaryPortfolio.printInfo();

        std::cout << "Leaving portfolio scope...\n";
    }

    std::cout << "\n=== 4. Aggregation: Trader uses Portfolio (shared_ptr) ===\n";

    auto mainPortfolio = std::make_shared<Portfolio>("Main", 2000.0);
    std::cout << "Portfolio owners: " << mainPortfolio.use_count() << '\n'; // 1

    {
        Trader trader("Alex", mainPortfolio); // ������� �������� shared_ptr
        std::cout << "Portfolio owners with trader: "
                  << mainPortfolio.use_count() << '\n'; // 2
        trader.printInfo();

        trader.buyIfGrowth(microsoft, forecast, 3);
        trader.sellIfDrop(microsoft, 380.0, 1);
        trader.sellIfDrop(microsoft, 450.0, 1);

        std::cout << "Leaving trader scope...\n";
    }

    std::cout << "Portfolio owners after trader destruction: "
              << mainPortfolio.use_count() << '\n'; // 1
    std::cout << "Portfolio still exists after trader destruction:\n";
    mainPortfolio->printInfo();

    std::cout << "\n=== 5. Validation rules ===\n";

    try
    {
        mainPortfolio->buyStock(microsoft, 1000);
    }
    catch (const std::invalid_argument &error)
    {
        std::cout << "Buy validation error: " << error.what() << '\n';
    }

    try
    {
        mainPortfolio->sellStock(microsoft, 50);
    }
    catch (const std::invalid_argument &error)
    {
        std::cout << "Sell validation error: " << error.what() << '\n';
    }

    try
    {
        wallet->withdraw(10000.0);
    }
    catch (const std::invalid_argument &error)
    {
        std::cout << "Wallet validation error: " << error.what() << '\n';
    }

    try
    {
        Trader brokenTrader("Nobody", nullptr);
    }
    catch (const std::invalid_argument &error)
    {
        std::cout << "Trader validation error: " << error.what() << '\n';
    }

    std::cout << "\n=== 6. unique_ptr: dynamic object, ownership transfer ===\n";

    {
        auto dynamicWallet = std::make_unique<Wallet>(250.0);
        dynamicWallet->printInfo();

        std::cout << "Leaving block...\n";
        // dynamicWallet ����������� ���, delete �� �����
    }
    std::cout << "Wallet destroyed on leaving the block\n";

    auto firstOwner = std::make_unique<Wallet>(300.0);
    auto secondOwner = std::move(firstOwner); // �������� ��������
    if (!firstOwner)
    {
        std::cout << "firstOwner is empty after std::move\n";
    }
    secondOwner->printInfo();
    secondOwner.reset(); // ��������� (������������) �������� ������
    std::cout << "Wallet destroyed after reset\n";

    std::cout << "\n=== 7. unique_ptr: dynamic array ===\n";

    {
        auto walletArray = std::make_unique<Wallet[]>(2);

        walletArray[0].deposit(10.0);
        walletArray[1].deposit(20.0);

        for (int i = 0; i < 2; ++i)
        {
            walletArray[i].printInfo();
        }

        std::cout << "Leaving block...\n";
    }

    std::cout << "\n=== 8. unique_ptr: array of dynamic objects ===\n";

    {
        std::unique_ptr<Wallet> walletShelf[2];
        walletShelf[0] = std::make_unique<Wallet>(100.0);
        walletShelf[1] = std::make_unique<Wallet>(200.0);

        for (int i = 0; i < 2; ++i)
        {
            walletShelf[i]->printInfo();
        }

        std::cout << "Leaving block...\n";
    }

    std::cout << "\n=== 9. shared_ptr: several owners ===\n";

    auto sharedPortfolio = std::make_shared<Portfolio>("Shared", 1500.0);
    std::cout << "use_count: " << sharedPortfolio.use_count() << '\n'; // 1
    {
        auto portfolioCopy = sharedPortfolio; // �����: ���������� 2
        std::cout << "use_count after copy: "
                  << sharedPortfolio.use_count() << '\n'; // 2
    }
    std::cout << "use_count after scope: "
              << sharedPortfolio.use_count() << '\n'; // 1

    std::cout << "\n=== 10. weak_ptr: observer ===\n";

    std::weak_ptr<Portfolio> portfolioObserver = sharedPortfolio;
    std::cout << "weak expired? " << portfolioObserver.expired() << '\n'; // 0
    if (auto locked = portfolioObserver.lock())
    {
        std::cout << "Still alive:\n";
        locked->printInfo();
    }

    sharedPortfolio.reset(); // ��������� �������� ������, Portfolio ������������
    std::cout << "After reset, weak expired? "
              << portfolioObserver.expired() << '\n'; // 1
    if (auto locked = portfolioObserver.lock())
    {
        std::cout << "Still alive\n";
    }
    else
    {
        std::cout << "Object is destroyed\n";
    }

    std::cout << "\nEnd of part 2 (remaining objects are destroyed below)\n";
}

int main()
{
    setlocale(LC_ALL, "Russian");

    runLab4Demo();

    std::cout << "\nPART 1: Shuupa's classes\n";
    runFriendPart();

    std::cout << "\nPART 2: my classes\n";
    runMyPart();

    return 0;
}