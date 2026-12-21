using CourseProjectCS.Combat.Effects;
using System.Collections.Generic;

namespace CourseProjectCS.Combat {
    internal interface IEffectReceiver {
        void AddEffect(BaseEffect effect);

        void ApplyEffects(EffectContext context);

        void RemoveExpiredEffects(bool isCombatEnd = false);

        IReadOnlyList<BaseEffect> Effects { get; }
    }
}
