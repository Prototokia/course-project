#include "events/witchdealevent.hpp"

#include "events/options/eventoptions.hpp"

#include <memory>

namespace events
{

WitchDealEvent::WitchDealEvent()
    : RandomEvent{ "Witch Deal" }
{
    AddOption(std::make_unique<WitchFightOption>());
    AddOption(std::make_unique<PayCoinsOption>());
}

}