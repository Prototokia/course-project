namespace CourseProjectCS.Combat.Effects {
    internal class StunEffect : BaseEffect {
        public StunEffect(EffectDurationType durationType, int remainingTurns) : base("Оглушение", durationType, remainingTurns) { }

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.ActionCheck)
                return;

            context.CanAct = false;
        }
    }
}
