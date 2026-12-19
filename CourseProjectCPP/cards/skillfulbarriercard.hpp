#pragma once

#include "basecard.hpp"

#include <memory>
#include <string>

namespace cards
{

class SkillfulBarrierCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 2;
    static constexpr auto VALUE = 8;
    static constexpr auto UPGRADE_BONUS = 3;

    static constexpr auto CARDS_TO_DRAW = 1;

    static constexpr auto NAME = "Skillful Barrier";

    inline static const std::string DESCRIPTION =
        std::string{ "Gain " } + std::to_string(VALUE)
        + " block and draw " + std::to_string(CARDS_TO_DRAW) + " card";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    SkillfulBarrierCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
