#pragma once

#include "basecard.hpp"

#include <memory>
#include <span>
#include <string>

namespace cards
{

class SoulSiphonCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 1;
    static constexpr auto VALUE = 1;
    static constexpr auto UPGRADE_BONUS = 1;

    static constexpr auto HEALTH_COST = 2;

    static constexpr auto NAME = "Soul Siphon";

    inline static const std::string DESCRIPTION =
        std::string{ "Gain " } + std::to_string(VALUE)
        + " mana and lose " + std::to_string(HEALTH_COST)
        + " HP at the start of each turn";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;

    bool ApplyUpgrade() override;

public:
    SoulSiphonCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
