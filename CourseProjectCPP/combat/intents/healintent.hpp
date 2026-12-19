#pragma once

#include "combat/iintent.hpp"

namespace combat
{

class HealIntent final : public IIntent
{
private:
    int m_heal;

public:
    explicit HealIntent(int heal);

    void Execute(entities::Enemy& enemy, combat::ITarget& target) override;

    [[nodiscard]] std::string GetDescription() const override;
};

}