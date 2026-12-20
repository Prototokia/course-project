#pragma once

#include <memory>
#include <optional>
#include <vector>
#include <cstddef>

#include "cards/basecard.hpp"
#include "combat/combatcontroller.hpp"

namespace combat
{

class BattleReward final
{
private:
    static constexpr int MIN_COINS = 15;
    static constexpr int MAX_COINS = 25;
    static constexpr std::size_t CARD_OPTIONS_COUNT = 3;

    int m_coins{ 0 };

    std::vector<std::unique_ptr<cards::BaseCard>> m_cardOptions;

    bool m_isClaimed{ false };

    BattleReward(int coins, std::vector<std::unique_ptr<cards::BaseCard>> cardOptions);

public:
    BattleReward(const BattleReward&) = delete;
    BattleReward& operator=(const BattleReward&) = delete;

    BattleReward(BattleReward&&) noexcept = default;
    BattleReward& operator=(BattleReward&&) noexcept = default;

    [[nodiscard]]
    static std::optional<BattleReward> Generate(const combat::CombatController& controller);

    [[nodiscard]]
    bool ChooseCard(entities::Player& player, std::size_t cardIndex);

    [[nodiscard]]
    int GetCoins() const noexcept
    {
        return m_coins;
    }

    [[nodiscard]]
    const std::vector<std::unique_ptr<cards::BaseCard>>& GetCardOptions() const noexcept
    {
        return m_cardOptions;
    }
};

}
