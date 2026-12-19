#pragma once

#include "basecard.hpp"
#include "combat/damagedealer.hpp"

#include <memory>
#include <span>
#include <string>

namespace cards
{

class FireStormCard final : public BaseCard, public combat::DamageDealer
{
private:
    static constexpr auto MANA_COST = 2;
    static constexpr auto VALUE = 12;
    static constexpr auto UPGRADE_BONUS = 3;

    static constexpr auto NAME = "Fire Storm";

    inline static const std::string DESCRIPTION =
        std::string{ "Deals " } + std::to_string(VALUE) + " damage to all enemies";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;

    bool ApplyUpgrade() override;

public:
    FireStormCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
