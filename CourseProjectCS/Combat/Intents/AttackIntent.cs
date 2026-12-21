using CourseProjectCS.Combat;
using CourseProjectCS.Entities.Enemies;
using System;

namespace CourseProjectCS.Combat.Intents {
    internal sealed class AttackIntent : IIntent {
        private readonly int _damage;

        public AttackIntent(int damage) {
            ArgumentOutOfRangeException.ThrowIfNegative(damage);

            _damage = damage;
        }

        public void Execute(Enemy enemy, ITarget target) {
            ((IDamageDealer)enemy).DealDamage(enemy, target, _damage);
        }

        public string Description => $"Атака: {_damage} урона";
    }
}
