#pragma once

#include <string>
#include "entities/player.hpp"


namespace events
{

class IEventOption
{
public:
    virtual ~IEventOption() noexcept = default;

    [[nodiscard]] virtual bool CanChoose(const entities::Player& player) const = 0;

    virtual void Execute(entities::Player& player) = 0;

    [[nodiscard]] virtual std::string GetDescription() const = 0;
};

}

