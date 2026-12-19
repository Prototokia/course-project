#include "combat/intents/attackintent.hpp"

#include <stdexcept>

namespace combat
{

AttackIntent::AttackIntent(int damage)
    : m_damage{ damage }
{
    if (damage < 0)
    {
        throw std::invalid_argument("Damage cannot be negative.");
    }
}

void AttackIntent::Execute(entities::Enemy& enemy, combat::ITarget& target)
{
    enemy.DealDamage(enemy, target, m_damage);
}

std::string AttackIntent::GetDescription() const
{
    return "Attack: " + std::to_string(m_damage) + " damage";
}

}