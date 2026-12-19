#pragma once

#include "basecard.hpp"

#include <memory>
#include <string>

namespace cards
{

class ManaSparkCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 0;
    static constexpr auto VALUE = 1;
    static constexpr auto UPGRADE_BONUS = 1;
    static constexpr auto NAME = "Mana Spark";

    inline static const std::string DESCRIPTION = std::string{ "Gain " } + std::to_string(VALUE) + " mana this turn";

    bool ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets) override;
    bool ApplyUpgrade() override;

public:
    ManaSparkCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
