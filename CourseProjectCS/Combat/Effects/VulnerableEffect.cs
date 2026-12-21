using CourseProjectCS.Utils;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class VulnerableEffect : BaseEffect {
        private const double VulnerableModifier = 125.0;

        public VulnerableEffect(EffectDurationType durationType, int remainingTurns) : base("Уязвимость", durationType, remainingTurns) { }

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.OutgoingDamage ||
                context.Amount <= 0) {
                return;
            }

            context.Amount = NumericUtils.ScaleByPercent(
                context.Amount,
                VulnerableModifier);
        }
    }
}
