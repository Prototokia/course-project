#include "combat/intents/healintent.hpp"

#include <stdexcept>

namespace combat
{

HealIntent::HealIntent(int heal)
    : m_heal{ heal }
{
    if (heal < 0)
    {
        throw std::invalid_argument("Heal amount cannot be negative.");
    }
}

void HealIntent::Execute(entities::Enemy& enemy, combat::ITarget& target)
{
    enemy.Heal(m_heal);
}

std::string HealIntent::GetDescription() const
{
    return "Heal " + std::to_string(m_heal) + " health";
}

}