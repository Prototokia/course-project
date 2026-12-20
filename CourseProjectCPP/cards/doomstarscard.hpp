#pragma once

#include "basecard.hpp"
#include "combat/damagedealer.hpp"

#include <memory>
#include <span>
#include <string>

namespace cards
{

class DoomStarsCard final : public BaseCard, public combat::DamageDealer
{
private:
    static constexpr auto MANA_COST = 2;
    static constexpr auto VALUE = 20;
    static constexpr auto UPGRADE_BONUS = 5;

    static constexpr auto SELF_DAMAGE = 5;

    static constexpr auto NAME = "Doom Stars";

    inline static const std::string DESCRIPTION =
        std::string{ "Deals " } + std::to_string(VALUE)
        + " damage to an enemy and " + std::to_string(SELF_DAMAGE)
        + " damage to yourself";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;

    bool ApplyUpgrade() override;

public:
    DoomStarsCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;

    [[nodiscard]]
    bool RequiresTargetSelection() const noexcept override
    {
        return true;
    }
};

}
