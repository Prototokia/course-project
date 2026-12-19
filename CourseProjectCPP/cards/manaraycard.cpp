#include "manaraycard.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace cards
{

ManaRayCard::ManaRayCard()
	: BaseCard{NAME, DESCRIPTION, CardType::eAttack, MANA_COST, VALUE}
{}

bool ManaRayCard::ApplyEffect(entities::Player& player, std::span<combat::ITarget* const> targets)
{
	if (targets.size() != 1 || targets.front() == nullptr)
	{
		return false;
	}

	DealDamage(player, *targets.front(), GetValue());

	return true;
}

bool ManaRayCard::ApplyUpgrade()
{
	const int newDamage = GetValue() + UPGRADE_BONUS;

	SetValue(newDamage);

	const std::string newDescription = std::string{ "Deals " } + std::to_string(newDamage) + " damage";

	SetTextAbility(newDescription);

	return true;
}

std::unique_ptr<BaseCard> ManaRayCard::Clone() const
{
	return std::make_unique<ManaRayCard>(*this);
}

std::string ManaRayCard::Describe() const
{
	return BaseCard::Describe()
		+ "\nEffect: Deals "
		+ std::to_string(GetValue())
		+ " damage.";
}

}