#pragma once

#include "basecard.hpp"
#include "combat/damagedealer.hpp"
#include "combat/itarget.hpp"

#include <memory>
#include <string>

namespace cards
{

class IceSpearCard final : public BaseCard, public combat::DamageDealer
{
private:
    static constexpr auto MANA_COST = 1;
    static constexpr auto VALUE = 8;
    static constexpr auto UPGRADE_BONUS = 3;

    static constexpr auto VULNERABLE_DURATION = 2;

    static constexpr auto NAME = "Ice Spear";

    inline static const std::string DESCRIPTION =
        std::string{ "Deals " } + std::to_string(VALUE)
        + " damage and applies Vulnerable for "
        + std::to_string(VULNERABLE_DURATION) + " turns";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    IceSpearCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;

    [[nodiscard]]
    bool RequiresTargetSelection() const noexcept override
    {
        return true;
    }
};

}