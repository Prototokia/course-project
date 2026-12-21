using System;
using System.Collections.Generic;
using CourseProjectCS.Combat.Effects;
using System;

namespace CourseProjectCS.Combat {
    internal interface IDamageDealer {
        void DealDamage(IEffectReceiver source, ITarget target, int amount) {
            ArgumentNullException.ThrowIfNull(source);
            ArgumentNullException.ThrowIfNull(target);
            ArgumentOutOfRangeException.ThrowIfNegative(amount);

            var outgoingContext = new EffectContext(EffectTrigger.OutgoingDamage, source, amount);

            source.ApplyEffects(outgoingContext);

            var finalDamage = outgoingContext.Amount;

            if (target is IEffectReceiver targetReceiver) {
                var incomingContext = new EffectContext(EffectTrigger.IncomingDamage, targetReceiver, finalDamage);

                targetReceiver.ApplyEffects(incomingContext);
                finalDamage = incomingContext.Amount;
            }

            target.TakeDamage(finalDamage);
        }
    }
}
