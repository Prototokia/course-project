#include "events/treasurechestevent.hpp"

#include "events/options/eventoptions.hpp"

#include <memory>

namespace events
{

TreasureChestEvent::TreasureChestEvent()
    : RandomEvent{ "Treasure Chest" }
{
    AddOption(std::make_unique<CardRewardOption>());
    AddOption(std::make_unique<GainCoinsOption>());
}

}