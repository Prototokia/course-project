#include "strengtheffect.hpp"

#include <limits>
#include <stdexcept>

namespace combat
{

StrengthEffect::StrengthEffect(DurationType durationType, int remainingTurns, int stacks)
    : BaseEffect{ "Strength", durationType, remainingTurns}
    , m_stacks{ stacks }
{
    if (stacks <= 0)
    {
        throw std::invalid_argument("Strength stacks must be positive.");
    }
}

void StrengthEffect::IncreaseStacks(int amount)
{
    if (amount <= 0 || amount > std::numeric_limits<int>::max() - m_stacks)
    {
        throw std::invalid_argument("Invalid strength increase.");
    }

    m_stacks += amount;
}

void StrengthEffect::Apply(EffectContext& context)
{
    if (context.trigger != EffectTrigger::eOutgoingDamage)
    {
        return;
    }

    if (context.amount <= 0)
    {
        return;
    }

    if (m_stacks > std::numeric_limits<int>::max() - context.amount)
    {
        throw std::overflow_error("Damage overflow.");
    }

    context.amount += m_stacks;
}

}