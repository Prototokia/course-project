#include "cardfactory.hpp"

#include "manaraycard.hpp"
#include "fireballcard.hpp"
#include "barriercard.hpp"
#include "magicintuitioncard.hpp"
#include "manasparkcard.hpp"
#include "clonecard.hpp"
#include "cometcard.hpp"
#include "icespearcard.hpp"
#include "skillfulbarriercard.hpp"
#include "fractalcard.hpp"
#include "firestormcard.hpp"
#include "healingcard.hpp"
#include "doomstarscard.hpp"
#include "soulsiphonecard.hpp"

#include <stdexcept>
#include <unordered_map>
#include <algorithm>
#include <array>
#include <random>
#include <vector>


namespace cards
{

std::unique_ptr<BaseCard> CardFactory::Create(std::string_view cardId)
{
    using Creator = std::unique_ptr<BaseCard>(*)();

    static const std::unordered_map<std::string_view, Creator> creators{
        { "mana-ray", []() -> std::unique_ptr<BaseCard> { return std::make_unique<ManaRayCard>(); } },
        { "fireball", []() -> std::unique_ptr<BaseCard> { return std::make_unique<FireballCard>(); } },
        { "barrier", []() -> std::unique_ptr<BaseCard> { return std::make_unique<BarrierCard>(); } },
        { "magic-intuition", []() -> std::unique_ptr<BaseCard> { return std::make_unique<MagicIntuitionCard>(); } },
        { "mana-flash", []() -> std::unique_ptr<BaseCard> { return std::make_unique<ManaSparkCard>(); } },
        { "clone", []() -> std::unique_ptr<BaseCard> { return std::make_unique<CloneCard>(); } },
        { "comet", []() -> std::unique_ptr<BaseCard> { return std::make_unique<CometCard>(); } },
        { "ice-spear", []() -> std::unique_ptr<BaseCard> { return std::make_unique<IceSpearCard>(); } },
        { "skillful-barrier", []() -> std::unique_ptr<BaseCard> { return std::make_unique<SkillfulBarrierCard>(); } },
        { "fractal", []() -> std::unique_ptr<BaseCard> { return std::make_unique<FractalCard>(); } },
        { "fire-storm", []() -> std::unique_ptr<BaseCard> { return std::make_unique<FireStormCard>(); } },
        { "healing", []() -> std::unique_ptr<BaseCard> { return std::make_unique<HealingCard>(); } },
        { "doom-stars", []() -> std::unique_ptr<BaseCard> { return std::make_unique<DoomStarsCard>(); } },
        { "soul-siphon", []() -> std::unique_ptr<BaseCard> { return std::make_unique<SoulSiphonCard>(); } }
    };

    const auto it = creators.find(cardId);

    if (it == creators.end())
    {
        throw std::invalid_argument("Unknown card ID.");
    }

    return it->second();
}

std::vector<std::unique_ptr<BaseCard>> CardFactory::CreateRandomSelection(std::size_t count)
{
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

    if (count > CARD_IDS.size())
    {
        throw std::invalid_argument("Requested card selection exceeds card catalog size.");
    }

    auto shuffledCardIds = CARD_IDS;

    std::mt19937 generator{ std::random_device{}() };

    std::shuffle(shuffledCardIds.begin(), shuffledCardIds.end(), generator);

    std::vector<std::unique_ptr<BaseCard>> cardOptions;
    cardOptions.reserve(count);

    for (std::size_t i = 0; i < count; i++)
    {
        cardOptions.push_back(Create(shuffledCardIds[i]));
    }

    return cardOptions;
}

}