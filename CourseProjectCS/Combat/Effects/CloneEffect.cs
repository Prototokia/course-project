using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class CloneEffect : BaseEffect {
        private bool _isConsumed;

        public bool IsConsumed => _isConsumed;

        public CloneEffect() : base("Клон", EffectDurationType.UntilCombatEnd, 0) {}

        public override void Apply(EffectContext context) {
            if (_isConsumed || context.Trigger != EffectTrigger.IncomingDamage || context.Amount <= 0)
                return;
            
            context.Amount = 0;
            _isConsumed = true;
        }

        public override string Describe() {
            return _isConsumed ? "Клон (использован)" : "Клон (активен)";
        }
    }
}
