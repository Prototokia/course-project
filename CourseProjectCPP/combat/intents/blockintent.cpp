#include "combat/intents/blockintent.hpp"

#include <stdexcept>

namespace combat
{

BlockIntent::BlockIntent(int block)
    : m_block{ block }
{
    if (block < 0)
    {
        throw std::invalid_argument("Damage cannot be negative.");
    }
}

void BlockIntent::Execute(entities::Enemy& enemy, combat::ITarget& target)
{
    enemy.GainBlock(m_block);
}

}