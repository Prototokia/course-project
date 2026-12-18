#include "weaknesseffect.hpp"

namespace combat
{

WeaknessEffect::WeaknessEffect(DurationType durationType, int remainingTurns)
	: BaseEffect(durationType, remainingTurns)
{}

void WeaknessEffect::Apply(IEffectReceiver&)
{
	// TODO: Добавить конкретную реализацию на этапе проектирования боевой системы
}

}