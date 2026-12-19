#pragma once

#include "combat/iintent.hpp"

#include <memory>
#include <vector>

namespace combat
{

class CompositeIntent final : public IIntent
{
private:
	std::vector<std::unique_ptr<IIntent>> m_intents;

public:
	void AddIntent(std::unique_ptr<IIntent> intent);

	void Execute(entities::Enemy& enemy, combat::ITarget& target) override;

	[[nodiscard]] std::string GetDescription() const override;
};

}