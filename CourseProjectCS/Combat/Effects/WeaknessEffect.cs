using CourseProjectCS.Utils;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class WeaknessEffect : BaseEffect {
        private const double WeaknessModifier = 75.0;

        public WeaknessEffect(EffectDurationType durationType, int remainingTurns) : base("Weakness", durationType, remainingTurns) {}

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.OutgoingDamage ||
                context.Amount <= 0) {
                return;
            }

            context.Amount = NumericUtils.ScaleByPercent(
                context.Amount,
                WeaknessModifier);
        }
    }
}
