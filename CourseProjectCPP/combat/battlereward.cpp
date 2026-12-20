#include "combat/battlereward.hpp"

#include "cards/cardfactory.hpp"
#include "entities/player.hpp"

#include <algorithm>
#include <array>
#include <random>
#include <string_view>
#include <utility>

namespace combat
{

BattleReward::BattleReward(int coins, std::vector<std::unique_ptr<cards::BaseCard>> cardOptions)
    : m_coins{ coins }
    , m_cardOptions{ std::move(cardOptions) }
{}

std::optional<BattleReward> BattleReward::Generate(const combat::CombatController& controller)
{
    if (controller.GetCombatState() != combat::CombatController::CombatState::ePlayerVictory)
    {
        return std::nullopt;
    }

    static constexpr std::array<std::string_view, 14> CARD_IDS{
        "mana-ray",
        "fireball",
        "barrier",
        "magic-intuition",
        "mana-flash",
        "clone",
        "comet",
        "ice-spear",
        "skillful-barrier",
        "fractal",
        "fire-storm",
        "healing",
        "doom-stars",
        "soul-siphon"
    };

    std::mt19937 generator{ std::random_device{}() };

    std::uniform_int_distribution<int> coinDistribution{ MIN_COINS, MAX_COINS };

    const int coins = coinDistribution(generator);

    auto shuffledCardIds = CARD_IDS;

    std::shuffle(shuffledCardIds.begin(), shuffledCardIds.end(), generator);

    std::vector<std::unique_ptr<cards::BaseCard>> cardOptions;
    cardOptions.reserve(CARD_OPTIONS_COUNT);

    for (std::size_t i = 0; i < CARD_OPTIONS_COUNT; ++i)
    {
        cardOptions.push_back(cards::CardFactory::Create(shuffledCardIds[i]));
    }

    return BattleReward{ coins, std::move(cardOptions) };
}

bool BattleReward::ChooseCard(entities::Player& player, std::size_t cardIndex)
{
    if (m_isClaimed || cardIndex >= m_cardOptions.size() || !m_cardOptions[cardIndex])
    {
        return false;
    }

    player.GainCoins(m_coins);

    std::shared_ptr<cards::BaseCard> selectedCard{ std::move(m_cardOptions[cardIndex]) };

    player.AddCardToDeck(selectedCard);

    m_isClaimed = true;

    return true;
}

}