using CourseProjectCS.Entities.Enemies;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Entities {
    internal static class EnemyFactory {
        private static readonly Dictionary<string, Func<Enemy>> Creators = new(StringComparer.Ordinal) {
            ["animated-armor"] = static () => new AnimatedArmor(),
            ["ghost"] = static () => new Ghost(),
            ["skeleton"] = static () => new Skeleton(),
            ["slime"] = static () => new Slime(),
            ["witch"] = static () => new Witch(),
            ["final-boss"] = static () => new FinalBoss()
        };

        public static Enemy Create(string enemyId) {
            ArgumentException.ThrowIfNullOrWhiteSpace(enemyId);

            if (!Creators.TryGetValue(enemyId, out var creator)) {
                throw new ArgumentException($"Неизвестный идентификатор противника: {enemyId}", nameof(enemyId));
            }

            return creator();
        }
    }
}