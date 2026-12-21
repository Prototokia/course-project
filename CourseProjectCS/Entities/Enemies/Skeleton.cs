using CourseProjectCS.Combat.Intents;
using CourseProjectCS.Entities.Enemies;

namespace CourseProjectCS.Entities {
    internal sealed class Skeleton : Enemy {
        private const int Health = 28;
        private const int QuickAttackDamage = 5;
        private const int HeavyAttackDamage = 10;

        public Skeleton() : base("Скелет", Health) {
            AddIntent(new AttackIntent(QuickAttackDamage));
            AddIntent(new AttackIntent(HeavyAttackDamage));
        }
    }
}