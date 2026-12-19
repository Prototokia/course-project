#pragma once

#include "combat/baseeffect.hpp"

namespace combat
{

class DrawCardPerTurnEffect final : public BaseEffect
{
private:
    int m_cardsToDraw;

public:
    explicit DrawCardPerTurnEffect(int cardsToDraw);

    void Apply(EffectContext& context) override;
};

}
