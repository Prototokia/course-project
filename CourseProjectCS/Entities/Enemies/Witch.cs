using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Combat.Intents;
using CourseProjectCS.Entities.Enemies;

namespace CourseProjectCS.Entities {
    internal sealed class Witch : Enemy {
        private const int Health = 32;
        private const int AttackDamage = 8;
        private const int BlockAmount = 15;

        private const int CurseDuration = 1;

        public Witch() : base("Ведьма", Health) {
            AddIntent(new AttackIntent(AttackDamage));

            var curseIntent = new CompositeIntent();

            curseIntent.AddIntent(new ApplyEffectIntent("Накладывает Ослабление на 1 ход",
                () => new WeaknessEffect(EffectDurationType.Turns, CurseDuration)));

            curseIntent.AddIntent(new ApplyEffectIntent("Накладывает Уязвимость на 1 ход",
                () => new VulnerableEffect(EffectDurationType.Turns, CurseDuration)));

            AddIntent(curseIntent);

            AddIntent(new BlockIntent(BlockAmount));
        }
    }
}
