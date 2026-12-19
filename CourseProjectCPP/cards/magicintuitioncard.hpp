#pragma once

#include "basecard.hpp"

#include <memory>
#include <string>

namespace cards
{

class MagicIntuitionCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 2;
    static constexpr auto VALUE = 1;

    static constexpr auto UPGRADE_COST_REDUCTION = 1;
    static constexpr auto UPGRADE_DRAW_BONUS = 1;

    static constexpr auto NAME = "Magic Intuition";

    inline static const std::string DESCRIPTION =  std::string{ "Draw " } + std::to_string(VALUE) + " additional card at the start of each turn";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    MagicIntuitionCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
