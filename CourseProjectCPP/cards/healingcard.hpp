#pragma once

#include "basecard.hpp"

#include <memory>
#include <span>
#include <string>

namespace cards
{

class HealingCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 1;
    static constexpr auto VALUE = 10;
    static constexpr auto UPGRADE_BONUS = 5;

    static constexpr auto NAME = "Healing";

    inline static const std::string DESCRIPTION = std::string{ "Restore " } + std::to_string(VALUE) + " health";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;

    bool ApplyUpgrade() override;

public:
    HealingCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
