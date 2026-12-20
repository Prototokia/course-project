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

    std::string Describe() const override
    {
        return "Draw " + std::to_string(m_cardsToDraw) + (m_cardsToDraw == 1 ? " card each turn" : " cards each turn");
    }
};

}
