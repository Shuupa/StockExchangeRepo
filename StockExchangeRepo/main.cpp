#include "Stock.hpp"
#include "Bond.hpp"
#include "ForecastModel.hpp"
#include "StockExchange.hpp"
#include "PriceLogger.hpp"
#include "ITradable.hpp"
#include "TradeExceptions.hpp"
#include "WalletExceptions.hpp"
#include "CommissionPolicies.hpp"
#include "Broker.hpp"
#include "MarketIndex.hpp"
#include "Wallet.hpp"
#include "Portfolio.hpp"
#include "AggressiveTrader.hpp"
#include "TraderDemo.hpp"

#include <vector>
#include <iostream>
#include <stdexcept>
#include <memory>
#include <string>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

// ===============================================================
// ДЕМОНСТРАЦИЯ ДЛЯ ЛР 5 (Полиморфизм)
// ===============================================================

// Один и тот же объект, два взгляда: как BaseAsset и как ITradable
void ShowBothViews(const BaseAsset& asset, const ITradable& tradable)
{
    std::cout << "через BaseAsset: " << asset.Describe() << "\n";
    std::cout << "через ITradable: в обращении " << tradable.GetAvailable() << " шт.\n";
}

// Раннее связывание: GetKind() не virtual, выбирается по типу ссылки (BaseAsset).
// Позднее связывание: Describe() virtual, выбирается по настоящему типу объекта.
void ShowBinding(const BaseAsset& asset)
{
    std::cout << "GetKind() [раннее]: " << asset.GetKind() << " | Describe() [позднее]: "
              << asset.Describe() << "\n";
}

// Проверка типа во время выполнения: купить можно только то, что реализует ITradable
void TryTrade(BaseAsset& asset, int quantity)
{
    if (auto* tradable = dynamic_cast<ITradable*>(&asset))
    {
        tradable->Buy(quantity);
    }
    else
    {
        std::cout << asset.GetTitle() << ": индекс нельзя купить напрямую\n";
    }
}

void runLab5Demo()
{
    std::cout << "ЛАБОРАТОРНАЯ 5: ПОЛИМОРФИЗМ\n";

    std::cout << "\n1. Интерфейс ITradable: Broker работает через него и не знает классов\n";
    Stock apple("AAPL", "Apple Inc.", 230.0, 100);
    Bond treasury("US Treasury", 1000.0, 5.0, 10);
    MarketIndex index("S&P 500", 5000.0);
    Broker broker("Брокер", std::make_unique<StandardCommission>()); // статическое конфигурирование
    broker.ExecuteOrder(apple, 10);
    broker.ExecuteOrder(treasury, 3);

    std::cout << "\n2. Множественное наследование: Stock наследует BaseAsset и ITradable\n";
    ShowBothViews(apple, apple);

    std::cout << "\n3. Раннее и позднее связывание\n";
    std::vector<std::unique_ptr<BaseAsset>> fund;
    fund.push_back(std::make_unique<Stock>("MSFT", "Microsoft", 420.0, 50));
    fund.push_back(std::make_unique<Bond>("Corporate Bond", 500.0, 8.5, 20));
    fund.push_back(std::make_unique<MarketIndex>("IMOEX", 3000.0));
    for (const auto& asset : fund)
    {
        ShowBinding(*asset);
    }

    std::cout << "\n4. dynamic_cast: торговать можно только тем, что реализует ITradable\n";
    for (const auto& asset : fund)
    {
        TryTrade(*asset, 5);
    }

    std::cout << "\n5. Конфигурирование: объект поведения задаёт правило комиссии\n";
    std::cout << "Тариф «" << broker.GetPolicyName() << "»: 10 x AAPL = "
              << broker.TotalCost(apple, 10) << "\n";
    broker.SetPolicy(std::make_unique<PremiumCommission>()); // динамическое: тариф сменили
    std::cout << "Тариф «" << broker.GetPolicyName() << "»: 10 x AAPL = "
              << broker.TotalCost(apple, 10) << "\n";
    broker.SetPolicy(std::make_unique<NoCommission>());
    std::cout << "Тариф «" << broker.GetPolicyName() << "»: 10 x AAPL = "
              << broker.TotalCost(apple, 10) << "\n";

    std::cout << "\n6. Исключения\n";
    std::cout << "а) бумаг не хватает: исключение перехватывает брокер\n";
    broker.ExecuteOrder(treasury, 50);

    std::cout << "б) бумаг больше нет: исключение перехватывает вызывающий код\n";
    try
    {
        treasury.Buy(1);
    }
    catch (const NotEnoughSharesException& error) // частный тип первым
    {
        std::cout << "Отказ: " << error.what() << "\n";
    }
    catch (const std::exception& error) // общий последним
    {
        std::cout << "ошибка: " << error.what() << "\n";
    }

    std::cout << "в) нарушение правила (количество <= 0)\n";
    try
    {
        apple.Sell(-5);
    }
    catch (const InvalidQuantityException& error)
    {
        std::cout << "Нарушение правила: " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "ошибка: " << error.what() << "\n";
    }
    std::cout << "AAPL в обращении после неудачной операции: " << apple.GetAvailable()
              << " (не изменилось)\n";

    std::cout << "г) успешная продажа после ошибок\n";
    apple.Sell(5);

    std::cout << "д) брокер без тарифа\n";
    try
    {
        Broker withoutPolicy("Без тарифа", nullptr);
    }
    catch (const std::invalid_argument& error)
    {
        std::cout << "Ошибка: " << error.what() << "\n";
    }

    std::cout << "\nКонец демонстрации ЛР 5 (дальше уничтожаются локальные объекты):\n";
}

// ===============================================================
// ДЕМОНСТРАЦИЯ ДЛЯ ЛР 4 (Наследование)
// ===============================================================
void runLab4Demo()
{
    std::cout << "ЛАБОРАТОРНАЯ 4: НАСЛЕДОВАНИЕ\n";

    std::cout << "\n1. Конструкторы: по умолчанию, с параметрами, копирования, перемещения\n";
    Stock empty;                              // по умолчанию
    Stock apple("AAPL", "Apple Inc.", 230.0); // с параметрами: сначала BaseAsset(), потом Stock()
    Bond govBond("US Treasury", 1000.0, 5.0);
    Stock copied = apple;                     // копирования
    Stock moved = std::move(copied);          // перемещения
    std::cout << "Сейчас существует акций: " << Stock::GetStockCount() << "\n";

    std::cout << "\n2. Полиморфизм и виртуальный деструктор\n";
    {
        std::vector<std::unique_ptr<BaseAsset>> assets;
        assets.push_back(std::make_unique<Stock>("MSFT", "Microsoft", 420.0));
        assets.push_back(std::make_unique<Bond>("Corporate Bond", 500.0, 8.5));

        for (const auto& asset : assets) {
            std::cout << asset->Describe() << "\n";
        }
        std::cout << "Выход из блока (виртуальные деструкторы: сначала наследник, затем база):\n";
    }

    std::cout << "\n3. Поверхностное и глубокое копирование (вложенный объект — история цен)\n";
    Stock original("SBER", "Sberbank", 300.0);
    original.RecordPrice(305.0);
    std::cout << "Оригинал: записей в истории " << original.HistorySize() << "\n";

    Stock deepCopy = original; // конструктор копирования — глубокая копия
    deepCopy.RecordPrice(350.0);
    std::cout << "После deepCopy.RecordPrice(): оригинал " << original.HistorySize()
        << ", копия " << deepCopy.HistorySize() << " (оригинал не изменился)\n";

    Stock shallowCopy(original, Stock::ShareHistory{}); // поверхностная копия — история общая
    shallowCopy.RecordPrice(310.0);
    std::cout << "После shallowCopy.RecordPrice(): оригинал " << original.HistorySize()
        << ", копия " << shallowCopy.HistorySize() << " (оригинал изменился)\n";
    std::cout << "Владельцев общей истории (use_count): " << original.HistoryUseCount() << "\n";

    std::unique_ptr<BaseAsset> cloned = original.Clone(); // виртуальный Clone() — глубокая копия
    std::cout << "Клон через Clone(): " << cloned->Describe() << "\n";

    std::cout << "\n4. this: присваивание, цепочка вызовов, передача объекта другому объекту\n";
    Stock a("A", "Company A", 100.0);
    Stock b("B", "Company B", 200.0);
    a = b;
    std::cout << "a после a = b: " << a.Describe() << "\n";
    a = a;
    std::cout << "a после a = a: " << a.Describe() << " (безопасно)\n";
    a.SetPrice(110.0).SetPrice(120.0); // каждый SetPrice возвращает *this
    std::cout << "a после цепочки SetPrice: " << a.Describe() << "\n";
    PriceLogger logger;
    a.ReportTo(logger); // внутри ReportTo объект передаёт себя (*this) журналу

    std::cout << "\n5. Работа со строками\n";
    const std::string label = apple.getTicker() + ": " + apple.GetTitle(); // конкатенация
    std::cout << "Строка: " << label << "\n";
    std::cout << "Длина: " << label.length() << "\n";
    const std::size_t colon = label.find(':'); // поиск
    std::cout << "Позиция ':' = " << colon << ", поиск 'Inc': " << label.find("Inc") << "\n";
    std::cout << "Тикер из строки (substr): " << label.substr(0, colon) << "\n"; // подстрока
    std::cout << "Сравнение: тикер == \"AAPL\": " << (apple.getTicker() == "AAPL")
        << ", " << (apple.getTicker().compare("MSFT") < 0 ? "AAPL раньше MSFT" : "AAPL позже MSFT")
        << "\n"; // сравнение

    std::cout << "\nКонец демонстрации ЛР 4 (дальше уничтожаются локальные объекты):\n";
}

// ===============================================================
// PART 1. Shuupa's classes
// ===============================================================

// Функция акцией не владеет и нигде её не сохраняет: ссылка в параметре допустима.
void showStock(const Stock& stock)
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
    try { apple->setPrice(-10.0); }
    catch (const std::invalid_argument& error) { std::cout << "Price validation error: " << error.what() << '\n'; }
    try { independentModel.printForecast(-100.0); }
    catch (const std::invalid_argument& error) { std::cout << "Forecast validation error: " << error.what() << '\n'; }

    std::cout << "\n5. unique_ptr: dynamic object, ownership transfer\n";
    {
        auto dynamicStock = std::make_unique<Stock>("TSLA", 250.0);
        dynamicStock->printInfo();
    }
    std::cout << "TSLA destroyed (unique_ptr out of scope)\n";

    auto novelty = std::make_unique<Stock>("NVDA", 135.0);
    auto anotherOwner = std::move(novelty);
    if (!novelty) { std::cout << "Original pointer is empty after move\n"; }
    anotherOwner->printInfo();

    std::cout << "\n6. Dynamic array of objects (vector)\n";
    std::vector<std::unique_ptr<Stock>> stockArray;
    stockArray.push_back(std::make_unique<Stock>("MSFT", 420.0));
    stockArray.push_back(std::make_unique<Stock>("NVDA", 135.0));
    for (const auto& s : stockArray) { s->printInfo(); }

    std::cout << "\n7. unique_ptr: array of dynamic objects\n";
    std::unique_ptr<Stock> shelf[2];
    shelf[0] = std::make_unique<Stock>("AMZN", 190.0);
    shelf[1] = std::make_unique<Stock>("GOOGL", 175.0);
    for (int i = 0; i < 2; ++i) { shelf[i]->printInfo(); }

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
    ForecastModel observer(first); // модель внутри хранит weak_ptr
    std::cout << "weak expired? " << weakWatcher.expired() << '\n';
    if (auto locked = weakWatcher.lock()) {
        std::cout << "Still alive: "; locked->printInfo();
    }
    observer.printForecast(10.0);
    first.reset();
    std::cout << "After reset, weak expired? " << weakWatcher.expired() << '\n';
    if (auto locked = weakWatcher.lock()) {
        std::cout << "Still alive: "; locked->printInfo();
    }
    else {
        std::cout << "Object is destroyed\n";
    }
    try { observer.printForecast(10.0); }
    catch (const std::runtime_error& error) { std::cout << "Forecast error: " << error.what() << '\n'; }
    std::cout << "End of part 1\n";
}

// ===============================================================
// PART 2. My classes
// ===============================================================
// Ссылка как параметр функции: функция кошельком не владеет и ссылку нигде не сохраняет.
void topUp(Wallet& target, double amount)
{
    target.deposit(amount);
    target.printInfo();
}

void runMyPart()
{
    std::cout << "=== 1. Объект, ссылка и наблюдатель ===\n";

    auto wallet = std::make_shared<Wallet>(500.0);

    // бывший Wallet* walletPointer: только наблюдает, кошельком не владеет
    std::weak_ptr<Wallet> walletObserver = wallet;

    // бывший Wallet& walletReference: теперь параметр функции
    topUp(*wallet, 100.0);

    if (auto locked = walletObserver.lock()) {
        std::cout << "Наблюдатель видит кошелёк: ";
        locked->printInfo();
    }

    std::cout << "\n=== 2. Акция и прогноз (классы Shuupa) ===\n";

    auto microsoftPtr = std::make_shared<Stock>("MSFT", 400.0);
    Stock& microsoft = *microsoftPtr;
    ForecastModel model(microsoftPtr);

    const double forecast = model.predictPrice(10.0);
    model.printForecast(10.0);

    std::cout << "\n=== 3. Композиция: портфель владеет кошельком ===\n";

    {
        Portfolio temporaryPortfolio("Временный", 1000.0);
        temporaryPortfolio.buyStock(microsoft, 2);
        temporaryPortfolio.printInfo();

        std::cout << "Выходим из области портфеля...\n";
    }

    std::cout << "\n=== 4. Агрегация: трейдер использует портфель (shared_ptr) ===\n";

    auto mainPortfolio = std::make_shared<Portfolio>("Основной", 2000.0);
    std::cout << "Владельцев портфеля: " << mainPortfolio.use_count() << '\n'; // 1

    {
        AggressiveTrader trader("Алексей", mainPortfolio); // трейдер копирует shared_ptr
        std::cout << "Владельцев вместе с трейдером: "
            << mainPortfolio.use_count() << '\n'; // 2
        std::cout << trader.Describe() << '\n';

        trader.BuyIfGrowth(microsoft, forecast, 3);
        trader.SellIfDrop(microsoft, 380.0, 1);
        trader.SellIfDrop(microsoft, 450.0, 1);

        std::cout << "Выходим из области трейдера...\n";
    }

    std::cout << "Владельцев после уничтожения трейдера: "
        << mainPortfolio.use_count() << '\n'; // 1
    std::cout << "Портфель жив после уничтожения трейдера:\n";
    mainPortfolio->printInfo();

    std::cout << "\n=== 5. Проверка правил ===\n";

    try {
        mainPortfolio->buyStock(microsoft, 1000);
    }
    catch (const InsufficientFundsException& error) {
        std::cout << "Ошибка покупки: " << error.what() << '\n';
    }

    try {
        mainPortfolio->sellStock(microsoft, 50);
    }
    catch (const NotEnoughHoldingsException& error) {
        std::cout << "Ошибка продажи: " << error.what() << '\n';
    }

    try {
        wallet->withdraw(10000.0);
    }
    catch (const InsufficientFundsException& error) {
        std::cout << "Ошибка кошелька: " << error.what() << '\n';
    }

    try {
        AggressiveTrader brokenTrader("Никто", nullptr);
    }
    catch (const std::invalid_argument& error) {
        std::cout << "Ошибка трейдера: " << error.what() << '\n';
    }

    std::cout << "\n=== 6. unique_ptr: динамический объект, передача владения ===\n";

    {
        auto dynamicWallet = std::make_unique<Wallet>(250.0);
        dynamicWallet->printInfo();

        std::cout << "Выходим из блока...\n";
        // dynamicWallet уничтожится сам, delete не нужен
    }
    std::cout << "Кошелёк уничтожен при выходе из блока\n";

    auto firstOwner = std::make_unique<Wallet>(300.0);
    auto secondOwner = std::move(firstOwner); // владение передано
    if (!firstOwner) {
        std::cout << "firstOwner пуст после std::move\n";
    }
    secondOwner->printInfo();
    secondOwner.reset(); // последний (единственный) владелец уходит
    std::cout << "Кошелёк уничтожен после reset\n";

    std::cout << "\n=== 7. unique_ptr: динамический массив ===\n";

    {
        auto walletArray = std::make_unique<Wallet[]>(2);

        walletArray[0].deposit(10.0);
        walletArray[1].deposit(20.0);

        for (int i = 0; i < 2; ++i) {
            walletArray[i].printInfo();
        }

        std::cout << "Выходим из блока...\n";
    }

    std::cout << "\n=== 8. unique_ptr: массив динамических объектов ===\n";

    {
        std::unique_ptr<Wallet> walletShelf[2];
        walletShelf[0] = std::make_unique<Wallet>(100.0);
        walletShelf[1] = std::make_unique<Wallet>(200.0);

        for (int i = 0; i < 2; ++i) {
            walletShelf[i]->printInfo();
        }

        std::cout << "Выходим из блока...\n";
    }

    std::cout << "\n=== 9. shared_ptr: несколько владельцев ===\n";

    auto sharedPortfolio = std::make_shared<Portfolio>("Общий", 1500.0);
    std::cout << "use_count: " << sharedPortfolio.use_count() << '\n'; // 1
    {
        auto portfolioCopy = sharedPortfolio; // копия: владельцев 2
        std::cout << "use_count после копии: "
            << sharedPortfolio.use_count() << '\n'; // 2
    }
    std::cout << "use_count после блока: "
        << sharedPortfolio.use_count() << '\n'; // 1

    std::cout << "\n=== 10. weak_ptr: наблюдатель ===\n";

    std::weak_ptr<Portfolio> portfolioObserver = sharedPortfolio;
    std::cout << "weak истёк? " << portfolioObserver.expired() << '\n'; // 0
    if (auto locked = portfolioObserver.lock()) {
        std::cout << "Объект жив:\n";
        locked->printInfo();
    }

    sharedPortfolio.reset(); // последний владелец уходит, Portfolio уничтожается
    std::cout << "После reset weak истёк? "
        << portfolioObserver.expired() << '\n'; // 1
    if (auto locked = portfolioObserver.lock()) {
        std::cout << "Объект жив\n";
    }
    else {
        std::cout << "Объект уничтожен\n";
    }

    std::cout << "\nКонец части 2 (остальные объекты уничтожаются ниже)\n";
}

int main()
{
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // исходники и вывод в UTF-8
#endif

    runLab5Demo();
    runTraderLab5Demo();

    std::cout << "\n";
    runLab4Demo();

    std::cout << "\nPART 1: Shuupa's classes\n";
    runFriendPart();

    std::cout << "\nPART 2: my classes\n";
    runMyPart();
    runTraderDemo();

    return 0;
}