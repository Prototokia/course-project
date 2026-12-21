using CourseProjectCS.Entities.Enemies;
using System;

namespace CourseProjectCS.Combat.Intents {
    internal sealed class BlockIntent : IIntent {
        private readonly int _block;

        public BlockIntent(int block) {
            ArgumentOutOfRangeException.ThrowIfNegative(block);

            _block = block;
        }

        public void Execute(Enemy enemy, ITarget target) {
            enemy.GainBlock(_block);
        }

        public string Description => $"Получить {_block} блока";
    }
}
