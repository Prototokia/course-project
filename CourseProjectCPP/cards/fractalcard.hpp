#pragma once

#include "basecard.hpp"

#include <memory>
#include <span>
#include <string>

namespace cards
{

class FractalCard final : public BaseCard
{
private:
    static constexpr auto MANA_COST = 2;
    static constexpr auto VALUE = 12;
    static constexpr auto UPGRADE_BONUS = 3;

    static constexpr auto WEAKNESS_DURATION = 1;

    static constexpr auto NAME = "Fractal";

    inline static const std::string DESCRIPTION =
        std::string{ "Gain " } + std::to_string(VALUE)
        + " block and apply Weakness to all enemies for "
        + std::to_string(WEAKNESS_DURATION) + " turn";

    bool ApplyEffect(
        entities::Player& player,
        std::span<combat::ITarget* const> targets
    ) override;

    bool ApplyUpgrade() override;

public:
    FractalCard();

    std::unique_ptr<BaseCard> Clone() const override;
    std::string Describe() const override;
};

}
