using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Combat.Intents;
using CourseProjectCS.Entities.Enemies;

namespace CourseProjectCS.Entities {
    internal sealed class Ghost : Enemy {
        private const int Health = 30;
        private const int AttackDamage = 7;
        private const int BlockAmount = 10;
        private const int VulnerableDuration = 2;

        public Ghost() : base("Призрак", Health) {

            AddIntent(new ApplyEffectIntent("Накладывает Уязвимость на 2 хода",
                () => new VulnerableEffect(EffectDurationType.Turns, VulnerableDuration)));

            AddIntent(new AttackIntent(AttackDamage));
            AddIntent(new BlockIntent(BlockAmount));
        }
    }
}
