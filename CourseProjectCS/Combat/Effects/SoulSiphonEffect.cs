using CourseProjectCS.Entities;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class SoulSiphonEffect : BaseEffect {
        private readonly int _manaPerTurn;
        private readonly int _healthCost;

        public SoulSiphonEffect(int manaPerTurn, int healthCost) : base("Сифон души", EffectDurationType.UntilCombatEnd, 0) {
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(manaPerTurn);
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(healthCost);

            _manaPerTurn = manaPerTurn;
            _healthCost = healthCost;
        }

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.TurnStart) 
                return;
            

            if (context.Receiver is not Player player) 
                throw new InvalidOperationException("Этот эффект требует игрока");
            

            player.GainMana(_manaPerTurn);

            var damageContext = new EffectContext(EffectTrigger.IncomingDamage, player, _healthCost);

            player.ApplyEffects(damageContext);
            player.TakeDamage(damageContext.Amount);
        }

        public override string Describe() {
            return $"Сифон души: +{_manaPerTurn} маны, -{_healthCost} HP за ход";
        }
    }
}
