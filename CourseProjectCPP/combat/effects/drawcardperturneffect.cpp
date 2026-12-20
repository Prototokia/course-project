#include "drawcardperturneffect.hpp"

#include "combat/effecttrigger.hpp"
#include "entities/player.hpp"

#include <stdexcept>

namespace combat
{

DrawCardPerTurnEffect::DrawCardPerTurnEffect(int cardsToDraw)
    : BaseEffect{ "Draw card per turn", DurationType::eUntilCombatEnd, 0}
    , m_cardsToDraw{ cardsToDraw }
{
    if (cardsToDraw <= 0)
    {
        throw std::invalid_argument("Cards to draw must be positive.");
    }
}

void DrawCardPerTurnEffect::Apply(EffectContext& context)
{
    if (context.trigger != EffectTrigger::eTurnStart)
    {
        return;
    }

    auto* player = dynamic_cast<entities::Player*>(&context.receiver);

    if (player == nullptr)
    {
        throw std::logic_error("DrawCardPerTurnEffect can only be applied to Player.");
    }

    for (int i = 0; i < m_cardsToDraw; ++i)
    {
        if (!player->DrawCard())
        {
            break;
        }
    }
}

}