#pragma once

#include "basecard.hpp"

#include <memory>
#include <string>

namespace cards
{

class CloneCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 3;
    static constexpr auto VALUE = 1;

    static constexpr auto UPGRADE_COST_REDUCTION = 1;

    static constexpr auto NAME = "Clone";

    inline static const std::string DESCRIPTION = "Prevent the next instance of incoming damage";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    CloneCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
