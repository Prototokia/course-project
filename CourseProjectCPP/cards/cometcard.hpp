#pragma once

#include "basecard.hpp"
#include "combat/damagedealer.hpp"
#include "combat/itarget.hpp"

#include <memory>
#include <string>

namespace cards
{

class CometCard final : public BaseCard, public combat::DamageDealer
{
private:
    static constexpr auto MANA_COST = 3;
    static constexpr auto VALUE = 33;
    static constexpr auto UPGRADE_BONUS = 7;

    static constexpr auto NAME = "Comet";

    inline static const std::string DESCRIPTION =
        std::string{ "Deals " } + std::to_string(VALUE) + " damage";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    CometCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;

    [[nodiscard]]
    bool RequiresTargetSelection() const noexcept override
    {
        return true;
    }
};

}
