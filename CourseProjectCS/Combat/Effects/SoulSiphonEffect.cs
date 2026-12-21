using CourseProjectCS.Entities;
using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class SoulSiphonEffect : BaseEffect {
        private readonly int _manaPerTurn;
        private readonly int _healthCost;

        public SoulSiphonEffect(int manaPerTurn, int healthCost) : base("Soul Siphon", EffectDurationType.UntilCombatEnd, 0) {
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(manaPerTurn);
            ArgumentOutOfRangeException.ThrowIfNegativeOrZero(healthCost);

            _manaPerTurn = manaPerTurn;
            _healthCost = healthCost;
        }

        public override void Apply(EffectContext context) {
            if (context.Trigger != EffectTrigger.TurnStart) 
                return;
            

            if (context.Receiver is not Player player) 
                throw new InvalidOperationException("Soul Siphon effect requires a Player.");
            

            player.GainMana(_manaPerTurn);

            var damageContext = new EffectContext(EffectTrigger.IncomingDamage, player, _healthCost);

            player.ApplyEffects(damageContext);
            player.TakeDamage(damageContext.Amount);
        }

        public override string Describe() {
            return $"Soul Siphon: +{_manaPerTurn} mana, -{_healthCost} HP per turn";
        }
    }
}
