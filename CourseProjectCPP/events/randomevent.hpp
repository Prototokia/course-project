#pragma once

#include "events/ieventoption.hpp"
#include "entities/player.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace events
{

class RandomEvent
{
private:
    std::string m_description;

    std::vector<std::unique_ptr<IEventOption>> m_options;

    bool m_isCompleted{ false };

public:
    explicit RandomEvent(std::string_view description);

    RandomEvent(const RandomEvent&) = delete;
    RandomEvent& operator=(const RandomEvent&) = delete;

    RandomEvent(RandomEvent&&) noexcept = default;
    RandomEvent& operator=(RandomEvent&&) noexcept = default;

    virtual ~RandomEvent() noexcept = default;

    void AddOption(std::unique_ptr<IEventOption> option);

    [[nodiscard]]
    std::vector<std::size_t> FindAvailableOptions(const entities::Player& player) const;

    [[nodiscard]]
    std::optional<EventAction> SelectOption(std::size_t optionIndex, entities::Player& player, std::optional<std::size_t> cardIndex = std::nullopt);

    [[nodiscard]]
    const IEventOption* GetOption(std::size_t optionIndex) const noexcept;

    [[nodiscard]]
    std::string_view GetDescription() const noexcept
    {
        return m_description;
    }

    [[nodiscard]]
    bool IsCompleted() const noexcept
    {
        return m_isCompleted;
    }
};

}