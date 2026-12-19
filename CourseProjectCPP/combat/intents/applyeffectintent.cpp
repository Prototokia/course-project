#include "combat/intents/applyeffectintent.hpp"
#include "combat/ieffectreceiver.hpp"

#include <stdexcept>
#include <utility>

namespace combat
{

ApplyEffectIntent::ApplyEffectIntent(std::function<std::unique_ptr<BaseEffect>()> effectFactory)
    : m_effectFactory{ std::move(effectFactory) }
{
    if (!m_effectFactory)
    {
        throw std::invalid_argument("Effect factory cannot be empty.");
    }
}

void ApplyEffectIntent::Execute(entities::Enemy&, combat::ITarget& target)
{
    auto* effectReceiver = dynamic_cast<IEffectReceiver*>(&target);

    if (!effectReceiver)
    {
        throw std::invalid_argument("Target must implement IEffectReceiver.");
    }

    auto effect = m_effectFactory();

    if (!effect)
    {
        throw std::runtime_error("Effect factory returned an empty effect.");
    }

    effectReceiver->AddEffect(std::move(effect));
}

}