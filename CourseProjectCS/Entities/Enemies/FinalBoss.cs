using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Combat.Intents;
using CourseProjectCS.Entities.Enemies;

namespace CourseProjectCS.Entities {
    internal sealed class FinalBoss : Enemy {
        private const int Health = 75;

        private const int CurseDuration = 2;

        private const int LastLessonDamage = 8;
        private const int LastLessonBlock = 12;

        private const int HolyDefenseBlock = 18;

        private const int JudgmentDamage = 18;

        private const int PunishmentDamage = 10;
        private const int StunDuration = 1;

        public FinalBoss() : base("Сорок второй апостол", Health) {

            var curseIntent = new CompositeIntent();

            curseIntent.AddIntent(new ApplyEffectIntent("Накладывает Ослабление на 2 хода",
                () => new WeaknessEffect(EffectDurationType.Turns, CurseDuration)));

            curseIntent.AddIntent(new ApplyEffectIntent("Накладывает Уязвимость на 2 хода",
                () => new VulnerableEffect(EffectDurationType.Turns, CurseDuration)));

            AddIntent(curseIntent);

            var lastLessonIntent = new CompositeIntent();

            lastLessonIntent.AddIntent(new AttackIntent(LastLessonDamage));

            lastLessonIntent.AddIntent(new BlockIntent(LastLessonBlock));

            AddIntent(lastLessonIntent);

            AddIntent(new BlockIntent(HolyDefenseBlock));

            AddIntent(new AttackIntent(JudgmentDamage));

            var punishmentIntent = new CompositeIntent();

            punishmentIntent.AddIntent(new AttackIntent(PunishmentDamage));

            punishmentIntent.AddIntent(new ApplyEffectIntent("Накладывает Оглушение на 1 ход",
                () => new StunEffect(EffectDurationType.Turns, StunDuration)));

            AddIntent(punishmentIntent);
        }
    }
}