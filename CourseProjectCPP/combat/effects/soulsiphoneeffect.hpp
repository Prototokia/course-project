#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class SoulSiphonEffect final : public BaseEffect
{
private:
    int m_manaPerTurn;
    int m_healthCost;

public:
    SoulSiphonEffect(int manaPerTurn, int healthCost);

    void Apply(EffectContext& context) override;

    std::string Describe() const override
    {
        return "Soul Siphon: +" + std::to_string(m_manaPerTurn) + " mana, -" + std::to_string(m_healthCost) + " HP per turn";
    }
};

}
