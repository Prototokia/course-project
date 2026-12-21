using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Combat.Intents;
using CourseProjectCS.Entities.Enemies;

namespace CourseProjectCS.Entities {
    internal sealed class AnimatedArmor : Enemy {
        private const int Health = 45;
        private const int BlockAmount = 12;

        private const int AttackDamage = 8;
        private const int HeavyAttackDamage = 12;

        private const int WeaknessDuration = 1;

        public AnimatedArmor(): base("Ожившие доспехи", Health) {
            AddIntent(new BlockIntent(BlockAmount));
            AddIntent(new AttackIntent(AttackDamage));
            AddIntent(new AttackIntent(HeavyAttackDamage));

            AddIntent(new ApplyEffectIntent("Накладывает Ослабление на 1 ход",
                () => new WeaknessEffect(EffectDurationType.Turns, WeaknessDuration)));

            var counterattackIntent = new CompositeIntent();

            counterattackIntent.AddIntent(new AttackIntent(AttackDamage));
            counterattackIntent.AddIntent(new BlockIntent(BlockAmount));

            AddIntent(counterattackIntent);
        }
    }
}