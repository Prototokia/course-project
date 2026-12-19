#include "combat/intents/compositeintent.hpp"

#include <utility>

namespace combat
{

void CompositeIntent::AddIntent(std::unique_ptr<IIntent> intent)
{
	if (!intent)
	{
		return;
	}

	m_intents.push_back(std::move(intent));
}

void CompositeIntent::Execute(entities::Enemy& enemy, combat::ITarget& target)
{
	for (const auto& intent : m_intents)
	{
		intent->Execute(enemy, target);
	}
}

}