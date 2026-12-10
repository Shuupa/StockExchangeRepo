#pragma once
#include "BaseAsset.hpp"

class Bond final : public BaseAsset { // final запрещает наследование
private:
    double m_couponRate;

public:
    Bond(const std::string& title, double price, double couponRate);

    // ƒеструктор печатает сообщение, поэтому остальные четыре операции заданы €вно.
    // —воей логики у них нет (Bond ресурсами не владеет) Ч берЄм то, что делает компил€тор.
    Bond(const Bond& other) = default;
    Bond(Bond&& other) noexcept = default;
    Bond& operator=(const Bond& other) = default;
    Bond& operator=(Bond&& other) noexcept = default;
    ~Bond() noexcept override;

    double GetDailyYield() const override;
    std::string Describe() const override;

    //  лонирование
    std::unique_ptr<BaseAsset> Clone() const override;
};
