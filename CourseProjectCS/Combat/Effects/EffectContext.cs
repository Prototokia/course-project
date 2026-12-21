using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat.Effects {
    internal sealed class EffectContext {
        public EffectTrigger Trigger { get; }
        public IEffectReceiver Receiver { get; }

        public int Amount { get; set; }
        public bool CanAct { get; set; }

        public EffectContext(
            EffectTrigger trigger,
            IEffectReceiver receiver,
            int amount = 0,
            bool canAct = true) {

            ArgumentNullException.ThrowIfNull(receiver);

            Trigger = trigger;
            Receiver = receiver;
            Amount = amount;
            CanAct = canAct;
        }
    }
}
