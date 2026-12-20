#include "events/brokenanvilevent.hpp"

#include "events/options/eventoptions.hpp"

#include <memory>

namespace events
{

BrokenAnvilEvent::BrokenAnvilEvent()
    : RandomEvent{ "Broken Anvil" }
{
    AddOption(std::make_unique<RemoveCardOption>(10, "Remove card from deck and lose 10 Health"));

    AddOption(std::make_unique<UpgradeRandomCardOption>());

    AddOption(std::make_unique<NothingOption>());
}

}