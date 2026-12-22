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

        private static readonly string[] RandomEnemyIds = [
            "animated-armor",
            "ghost",
            "skeleton",
            "slime",
            "witch"
        ];

        public static Enemy Create(string enemyId) {
            ArgumentException.ThrowIfNullOrWhiteSpace(enemyId);

            if (!Creators.TryGetValue(enemyId, out var creator)) {
                throw new ArgumentException($"Неизвестный идентификатор противника: {enemyId}", nameof(enemyId));
            }

            return creator();
        }

        public static List<Enemy> CreateRandomEnemies(Random random) {
            ArgumentNullException.ThrowIfNull(random);

            var availableEnemyIds = (string[])RandomEnemyIds.Clone();

            for (var i = availableEnemyIds.Length - 1; i > 0; i--) {
                var j = random.Next(i + 1);

                (availableEnemyIds[i], availableEnemyIds[j]) =
                    (availableEnemyIds[j], availableEnemyIds[i]);
            }

            var enemyCount = random.Next(1, 3);
            var enemies = new List<Enemy>(enemyCount);

            for (var i = 0; i < enemyCount; i++) {
                enemies.Add(Create(availableEnemyIds[i]));
            }

            return enemies;
        }
    }
}