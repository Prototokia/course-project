using CourseProjectCS.Cards;
using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Dungeon.Rooms {
    internal sealed class CombatRoom : BaseRoom {
        private readonly List<Enemy> _enemies;

        public CombatRoom(IReadOnlyList<Enemy> enemies) {
            ArgumentNullException.ThrowIfNull(enemies);

            if (enemies.Count == 0) {
                throw new ArgumentException("Боевая комната должна содержать хотя бы одного противника.", nameof(enemies));
            }

            foreach (var enemy in enemies) {
                if (enemy is null) {
                    throw new ArgumentException("Коллекция противников не может содержать null.", nameof(enemies));
                }
            }

            _enemies = new List<Enemy>(enemies);
        }

        public override void Interact(Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (IsVisited) {
                Console.WriteLine("Эта боевая комната уже пройдена.");
                return;
            }

            MarkVisited();

            var controller = new CombatController(player, _enemies);

            controller.StartCombat();

            var turn = 1;
            var statusMessage = string.Empty;

            while (!controller.IsCombatFinished) {
                if (!controller.CanPlayerAct) {
                    statusMessage = "Игрок не может действовать в этом ходу.";

                    RenderCombatScreen(player, turn, false, statusMessage);
                    statusMessage = string.Empty;

                    controller.RunEnemyPhase();
                    turn++;

                    continue;
                }

                RenderCombatScreen(player, turn, true, statusMessage);
                statusMessage = string.Empty;

                Console.Write("Выберите карту (0 — завершить ход): ");

                var input = Console.ReadLine();

                if (input is null) {
                    return;
                }

                if (!int.TryParse(input, out var cardChoice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (cardChoice == 0) {
                    controller.RunEnemyPhase();
                    turn++;

                    continue;
                }

                if (cardChoice < 1 || cardChoice > player.Hand.Count) {
                    statusMessage = "Некорректный выбор карты.";
                    continue;
                }

                var cardIndex = cardChoice - 1;
                var card = player.Hand[cardIndex];

                int? targetIndex = null;

                if (card.RequiresTargetSelection) {
                    RenderTargetSelection();

                    Console.Write("Выберите цель: ");

                    input = Console.ReadLine();

                    if (input is null) {
                        return;
                    }

                    if (!int.TryParse(input, out var targetChoice)) {
                        statusMessage = "Некорректный ввод.";
                        continue;
                    }

                    if (targetChoice == 0) {
                        statusMessage = "Выбор цели отменён.";
                        continue;
                    }

                    if (targetChoice < 1 || targetChoice > _enemies.Count) {
                        statusMessage = "Некорректная цель.";
                        continue;
                    }

                    var selectedTarget = targetChoice - 1;

                    if (_enemies[selectedTarget].CurrentHealth <= 0) {
                        statusMessage = "Этот противник уже побеждён.";
                        continue;
                    }

                    targetIndex = selectedTarget;
                }

                if (controller.TryPlayCard(cardIndex, targetIndex)) {
                    statusMessage = "Карта успешно разыграна.";
                }
                else {
                    statusMessage = "Не удалось разыграть карту.";
                }
            }

            RenderCombatResult(controller.State);

            switch (controller.State) {
                case CombatState.PlayerVictory:
                    HandleVictory(player, controller);
                    break;

                case CombatState.PlayerDefeat:
                    Console.WriteLine("Награда не получена.");
                    break;
            }
        }

        public bool IsCleared {
            get {
                if (_enemies.Count == 0) {
                    return false;
                }

                foreach (var enemy in _enemies) {
                    if (enemy.CurrentHealth > 0) {
                        return false;
                    }
                }

                return true;
            }
        }

        private void HandleVictory(Player player, CombatController controller) {
            var reward = BattleReward.Generate(controller);

            if (reward is null) {
                Console.WriteLine("Не удалось создать награду за бой.");
                return;
            }

            RenderRewards(reward);

            while (true) {
                Console.Write(
                    $"Выберите карту (1-{reward.CardOptions.Count}): ");

                var input = Console.ReadLine();

                if (input is null) {
                    return;
                }

                if (!int.TryParse(input, out var selectedIndex)) {
                    Console.WriteLine("Некорректный ввод.");
                    continue;
                }

                if (selectedIndex < 1 ||
                    selectedIndex > reward.CardOptions.Count) {

                    Console.WriteLine("Некорректный выбор карты.");
                    continue;
                }

                if (reward.ChooseCard(player, selectedIndex - 1)) {
                    Console.WriteLine("\nНаграда получена!");
                    Console.WriteLine($"Текущие монеты: {player.Coins}");
                    Console.WriteLine("\nОбновлённая колода:");

                    foreach (var (cardName, count) in player.DeckComposition) {
                        Console.WriteLine($"{cardName}: {count}");
                    }

                    break;
                }

                Console.WriteLine("Не удалось получить награду.");
            }
        }

        private void RenderCombatScreen(
            Player player,
            int turn,
            bool canAct,
            string statusMessage) {

            Console.Clear();

            Console.WriteLine("========================================");
            Console.WriteLine($"                 БОЙ — ХОД {turn}");
            Console.WriteLine("========================================");

            Console.WriteLine(
                $"\nИгрок: {player.CurrentHealth}/{player.MaxHealth} HP" +
                $" | Блок: {player.CurrentBlock}" +
                $" | Мана: {player.CurrentMana}/{player.MaxMana}" +
                $" | Монеты: {player.Coins}");

            if (player.Effects.Count > 0) {
                Console.WriteLine("\nЭффекты игрока:");

                foreach (var effect in player.Effects) {
                    Console.WriteLine($"  {effect.Describe()}");
                }
            }

            Console.WriteLine("\nПРОТИВНИКИ");

            for (var i = 0; i < _enemies.Count; i++) {
                var enemy = _enemies[i];

                Console.Write($"[{i + 1}] {enemy.Name}: ");

                if (enemy.CurrentHealth <= 0) {
                    Console.WriteLine("Побеждён");
                    continue;
                }

                Console.WriteLine(
                    $"{enemy.CurrentHealth}/{enemy.MaxHealth} HP" +
                    $" | Блок: {enemy.Block}");

                if (enemy.CurrentIntent is not null) {
                    Console.WriteLine(
                        $"    Намерение: {enemy.CurrentIntent.Description}");
                }

                foreach (var effect in enemy.Effects) {
                    Console.WriteLine($"    {effect.Describe()}");
                }
            }

            Console.WriteLine("\nВАША РУКА");

            for (var i = 0; i < player.Hand.Count; i++) {
                var card = player.Hand[i];

                Console.WriteLine(
                    $"[{i + 1}] {card.Name} | {card.Cost} маны");

                Console.WriteLine($"    {card.TextAbility}");
            }

            if (canAct) {
                Console.WriteLine("\n[0] Завершить ход");
            }
            else {
                Console.WriteLine("\nИгрок не может действовать.");
            }

            if (!string.IsNullOrEmpty(statusMessage)) {
                Console.WriteLine($"\n{statusMessage}");
            }
        }

        private void RenderTargetSelection() {
            Console.WriteLine("\nВЫБОР ЦЕЛИ");

            for (var i = 0; i < _enemies.Count; i++) {
                var enemy = _enemies[i];

                var status = enemy.CurrentHealth > 0
                    ? $"{enemy.CurrentHealth}/{enemy.MaxHealth} HP"
                    : "Побеждён";

                Console.WriteLine($"[{i + 1}] {enemy.Name} — {status}");
            }

            Console.WriteLine("[0] Отмена");
        }

        private static void RenderCombatResult(CombatState result) {
            Console.WriteLine("\n========================================");

            switch (result) {
                case CombatState.PlayerVictory:
                    Console.WriteLine("ПОБЕДА!");
                    break;

                case CombatState.PlayerDefeat:
                    Console.WriteLine("ПОРАЖЕНИЕ!");
                    break;
            }

            Console.WriteLine("========================================");
        }

        private static void RenderRewards(BattleReward reward) {
            Console.WriteLine("\n========================================");
            Console.WriteLine("             НАГРАДА ЗА БОЙ");
            Console.WriteLine("========================================");

            Console.WriteLine($"Монеты: {reward.Coins}");

            Console.WriteLine("\nВыберите одну карту:");

            for (var i = 0; i < reward.CardOptions.Count; i++) {
                var card = reward.CardOptions[i];

                Console.WriteLine($"\n[{i + 1}] {card.Name}");
                Console.WriteLine($"    Тип: {card.Type}");
                Console.WriteLine($"    Стоимость: {card.Cost} маны");
                Console.WriteLine($"    {card.TextAbility}");
            }
        }
    }
}