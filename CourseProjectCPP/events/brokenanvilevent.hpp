#pragma once

#include "events/randomevent.hpp"

namespace events
{

class BrokenAnvilEvent final : public RandomEvent
{
public:
    BrokenAnvilEvent();
};

}
