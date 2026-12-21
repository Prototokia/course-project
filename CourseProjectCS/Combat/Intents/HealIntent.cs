using CourseProjectCS.Entities.Enemies;
using System;

namespace CourseProjectCS.Combat.Intents {
    internal sealed class HealIntent : IIntent {
        private readonly int _heal;

        public HealIntent(int heal) {
            ArgumentOutOfRangeException.ThrowIfNegative(heal);

            _heal = heal;
        }

        public void Execute(Enemy enemy, ITarget target) {
            enemy.Heal(_heal);
        }

        public string Description => $"Восстановить {_heal} здоровья";
    }
}