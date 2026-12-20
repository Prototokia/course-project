#include "events/options/eventoptions.hpp"

#include "entities/player.hpp"

#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace events
{

// WitchFightOption

bool WitchFightOption::CanChoose(const entities::Player&) const
{
    return true;
}

bool WitchFightOption::RequiresCardSelection() const noexcept
{
    return false;
}

std::optional<EventAction> WitchFightOption::Execute(entities::Player&, std::optional<std::size_t>)
{
    return EventAction::eStartWitchCombat;
}

std::string_view WitchFightOption::GetDescription() const noexcept
{
    return "Engage in battle with a witch";
}




bool PayCoinsOption::CanChoose(const entities::Player& player) const
{
    return player.GetCoins() >= COINS_AMOUNT;
}

bool PayCoinsOption::RequiresCardSelection() const noexcept
{
    return false;
}

std::optional<EventAction> PayCoinsOption::Execute(entities::Player& player, std::optional<std::size_t>)
{
    if (!player.TrySpendCoins(COINS_AMOUNT))
    {
        return std::nullopt;
    }

    return EventAction::eNone;
}

std::string_view PayCoinsOption::GetDescription() const noexcept
{
    return "Give 40 gold";
}



RemoveCardOption::RemoveCardOption(int healthLoss, std::string_view description)
    : m_healthLoss{ healthLoss }
    , m_description{ description }
{
    if (healthLoss < 0)
    {
        throw std::invalid_argument("Health loss cannot be negative.");
    }
}

bool RemoveCardOption::CanChoose(const entities::Player& player) const
{
    return player.GetDeckCardCount() > 0;
}

bool RemoveCardOption::RequiresCardSelection() const noexcept
{
    return true;
}

std::optional<EventAction> RemoveCardOption::Execute(entities::Player& player, std::optional<std::size_t> cardIndex)
{
    const int deckCardCount = player.GetDeckCardCount();

    if (!cardIndex || *cardIndex >= static_cast<std::size_t>(deckCardCount) || *cardIndex > static_cast<std::size_t>(std::numeric_limits<int>::max()))
    {
        return std::nullopt;
    }

    if (!player.RemoveCardFromDeck(static_cast<int>(*cardIndex)))
    {
        return std::nullopt;
    }

    if (m_healthLoss > 0)
    {
        player.TakeDamage(m_healthLoss);
    }

    return EventAction::eNone;
}

std::string_view RemoveCardOption::GetDescription() const noexcept
{
    return m_description;
}



bool UpgradeRandomCardOption::CanChoose(const entities::Player& player) const
{
    for (int i = 0; i < player.GetDeckCardCount(); i++)
    {
        const auto card = player.GetDeckCardAt(i);

        if (card && !card->IsUpgraded())
        {
            return true;
        }
    }

    return false;
}

bool UpgradeRandomCardOption::RequiresCardSelection() const noexcept
{
    return false;
}

std::optional<EventAction> UpgradeRandomCardOption::Execute(entities::Player& player, std::optional<std::size_t>)
{
    std::vector<int> upgradeableCardIndices;

    for (int i = 0; i < player.GetDeckCardCount(); i++)
    {
        const auto card = player.GetDeckCardAt(i);

        if (card && !card->IsUpgraded())
        {
            upgradeableCardIndices.push_back(i);
        }
    }

    if (upgradeableCardIndices.empty())
    {
        return std::nullopt;
    }

    std::mt19937 generator{ std::random_device{}() };

    std::uniform_int_distribution<std::size_t> distribution{ 0, upgradeableCardIndices.size() - 1 };

    const int selectedIndex = upgradeableCardIndices[distribution(generator)];

    const auto selectedCard = player.GetDeckCardAt(selectedIndex);

    if (!selectedCard || !selectedCard->Upgrade())
    {
        return std::nullopt;
    }

    player.TakeDamage(HEALTH_LOSS);

    return EventAction::eNone;
}

std::string_view UpgradeRandomCardOption::GetDescription() const noexcept
{
    return "Upgrade a random card and lose 3 Health";
}



bool NothingOption::CanChoose(const entities::Player&) const
{
    return true;
}

bool NothingOption::RequiresCardSelection() const noexcept
{
    return false;
}

std::optional<EventAction> NothingOption::Execute(entities::Player&, std::optional<std::size_t>)
{
    return EventAction::eNone;
}

std::string_view NothingOption::GetDescription() const noexcept
{
    return "Do nothing";
}



bool CardRewardOption::CanChoose(const entities::Player&) const
{
    return true;
}

bool CardRewardOption::RequiresCardSelection() const noexcept
{
    return false;
}

std::optional<EventAction> CardRewardOption::Execute(entities::Player&, std::optional<std::size_t>)
{
    return EventAction::eCardReward;
}

std::string_view CardRewardOption::GetDescription() const noexcept
{
    return "Get 3 cards to choose from";
}



bool GainCoinsOption::CanChoose(const entities::Player&) const
{
    return true;
}

bool GainCoinsOption::RequiresCardSelection() const noexcept
{
    return false;
}

std::optional<EventAction> GainCoinsOption::Execute(entities::Player& player, std::optional<std::size_t>)
{
    player.GainCoins(COINS_AMOUNT);

    return EventAction::eNone;
}

std::string_view GainCoinsOption::GetDescription() const noexcept
{
    return "Gain 50 gold";
}

}