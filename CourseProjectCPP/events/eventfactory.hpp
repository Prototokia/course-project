#pragma once

#include "events/randomevent.hpp"

#include <memory>
#include <string_view>

namespace events
{

class EventFactory final
{
public:
    EventFactory() = delete;

    [[nodiscard]]
    static std::unique_ptr<RandomEvent> Create(std::string_view eventId);

    [[nodiscard]]
    static std::unique_ptr<RandomEvent> CreateRandom();
};

}