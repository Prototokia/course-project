using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Combat.Intents;
using CourseProjectCS.Entities.Enemies;

namespace CourseProjectCS.Entities {
    internal sealed class Slime : Enemy {
        private const int Health = 30;
        private const int AttackDamage = 6;
        private const int WeaknessDuration = 1;

        public Slime() : base("Слизень", Health) {

            AddIntent(new AttackIntent(AttackDamage));

            AddIntent(new ApplyEffectIntent("Накладывает слабость на 1 ход",
                () => new WeaknessEffect(EffectDurationType.Turns, WeaknessDuration)));
        }
    }
}
