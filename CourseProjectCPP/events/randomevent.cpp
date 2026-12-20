#include "events/randomevent.hpp"

#include <stdexcept>
#include <utility>

namespace events
{

RandomEvent::RandomEvent(std::string_view description)
    : m_description{ description }
{
}

void RandomEvent::AddOption(std::unique_ptr<IEventOption> option)
{
    if (m_isCompleted)
    {
        throw std::logic_error("Cannot add an option to a completed event.");
    }

    if (!option)
    {
        throw std::invalid_argument("Event option cannot be null.");
    }

    m_options.push_back(std::move(option));
}

std::vector<std::size_t> RandomEvent::FindAvailableOptions(const entities::Player& player) const
{
    std::vector<std::size_t> availableOptions;

    if (m_isCompleted)
    {
        return availableOptions;
    }

    for (std::size_t i = 0; i < m_options.size(); ++i)
    {
        if (m_options[i]->CanChoose(player))
        {
            availableOptions.push_back(i);
        }
    }

    return availableOptions;
}

bool RandomEvent::SelectOption(std::size_t optionIndex, entities::Player& player)
{
    if (m_isCompleted || optionIndex >= m_options.size())
    {
        return false;
    }

    IEventOption& option = *m_options[optionIndex];

    if (!option.CanChoose(player))
    {
        return false;
    }

    option.Execute(player);

    m_isCompleted = true;

    return true;
}

const IEventOption* RandomEvent::GetOption(std::size_t optionIndex) const noexcept
{
    if (optionIndex >= m_options.size())
    {
        return nullptr;
    }

    return m_options[optionIndex].get();
}

}