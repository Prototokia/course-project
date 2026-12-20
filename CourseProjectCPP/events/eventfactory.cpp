#include "events/eventfactory.hpp"

#include "events/witchdealevent.hpp"
#include "events/altarofforgettingevent.hpp"
#include "events/brokenanvilevent.hpp"
#include "events/treasurechestevent.hpp"

#include <array>
#include <random>
#include <stdexcept>
#include <unordered_map>

namespace events
{

std::unique_ptr<RandomEvent> EventFactory::Create(std::string_view eventId)
{
    using Creator = std::unique_ptr<RandomEvent>(*)();

    static const std::unordered_map<std::string_view, Creator> creators{
        { "witch-deal", []() -> std::unique_ptr<RandomEvent> { return std::make_unique<WitchDealEvent>(); } },
        { "altar-of-forgetting", []() -> std::unique_ptr<RandomEvent> { return std::make_unique<AltarOfForgettingEvent>(); } },
        { "broken-anvil", []() -> std::unique_ptr<RandomEvent> { return std::make_unique<BrokenAnvilEvent>(); } },
        { "treasure-chest", []() -> std::unique_ptr<RandomEvent> { return std::make_unique<TreasureChestEvent>(); } }
    };

    const auto it = creators.find(eventId);

    if (it == creators.end())
    {
        throw std::invalid_argument("Unknown event ID.");
    }

    return it->second();
}

std::unique_ptr<RandomEvent> EventFactory::CreateRandom()
{
    static constexpr std::array<std::string_view, 4> EVENT_IDS{
        "witch-deal",
        "altar-of-forgetting",
        "broken-anvil",
        "treasure-chest"
    };

    static std::mt19937 generator{ std::random_device{}() };

    std::uniform_int_distribution<std::size_t> distribution{ 0, EVENT_IDS.size() - 1 };

    return Create(EVENT_IDS[distribution(generator)]);
}

}