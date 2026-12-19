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
};

}
