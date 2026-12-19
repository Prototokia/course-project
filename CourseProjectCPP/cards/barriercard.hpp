#pragma once

#include "basecard.hpp"
#include "entities/player.hpp"

#include <string>

namespace cards
{

class BarrierCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 1;
    static constexpr auto VALUE = 5;
    static constexpr auto UPGRADE_BONUS = 3;
    static constexpr auto NAME = "Barrier";

    inline static const std::string DESCRIPTION = std::string{ "Gain " } + std::to_string(VALUE) + " block";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    BarrierCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}