#include "events/altarofforgettingevent.hpp"

#include "events/options/eventoptions.hpp"

#include <memory>

namespace events
{

AltarOfForgettingEvent::AltarOfForgettingEvent()
    : RandomEvent{ "Altar of Forgetting" }
{
    AddOption(std::make_unique<RemoveCardOption>(0, "Remove card from deck"));

    AddOption(std::make_unique<NothingOption>());
}

}