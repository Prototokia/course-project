#pragma once

#include <string>
#include "entities/player.hpp"
#include "events/eventaction.hpp"

#include <cstddef>
#include <optional>
#include <string_view>


namespace events
{

class IEventOption
{
public:
    virtual ~IEventOption() noexcept = default;

    [[nodiscard]] virtual bool CanChoose(const entities::Player& player) const = 0;

    [[nodiscard]]
    virtual bool RequiresCardSelection() const noexcept = 0;

    [[nodiscard]]
    virtual std::optional<EventAction> Execute(entities::Player& player, std::optional<std::size_t> cardIndex = std::nullopt) = 0;

    [[nodiscard]]
    virtual std::string_view GetDescription() const noexcept = 0;
};

}

