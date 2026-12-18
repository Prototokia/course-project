#include "vulnerableeffect.hpp"

namespace combat
{

VulnerableEffect::VulnerableEffect(DurationType durationType, int remainingTurns)
	: BaseEffect(durationType, remainingTurns)
{}

void VulnerableEffect::Apply(IEffectReceiver&)
{
	// TODO: Добавить конкретную реализацию на этапе проектирования боевой системы
}

}