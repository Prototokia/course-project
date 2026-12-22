using System;
using System.Collections.Generic;
using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using CourseProjectCS.UI;
using CourseProjectCS.Utils;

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
            var view = new CombatView();

            controller.StartCombat();

            var round = 1;
            var statusMessage = string.Empty;

            while (!controller.IsCombatFinished) {
                if (!controller.CanPlayerAct) {
                    statusMessage = "Игрок не может действовать в этом ходу.";

                    view.RenderCombatScreen(player, _enemies, round, false, statusMessage);

                    statusMessage = string.Empty;

                    controller.RunEnemyPhase();
                    round++;

                    continue;
                }

                view.RenderCombatScreen(player, _enemies, round, true, statusMessage);

                statusMessage = string.Empty;

                Console.Write("Выберите карту (0 — завершить ход): ");

                if (!ConsoleInput.TryReadInteger(out var cardChoice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (cardChoice == 0) {
                    controller.RunEnemyPhase();
                    round++;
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
                    view.RenderTargetSelection(_enemies);

                    Console.Write("Выберите цель (0 — отмена): ");

                    if (!ConsoleInput.TryReadInteger(out var targetChoice)) {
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

                statusMessage = controller.TryPlayCard(cardIndex, targetIndex) ? "Карта успешно разыграна." : "Не удалось разыграть карту.";
            }

            view.RenderCombatResult(controller.State);

            switch (controller.State) {
                case CombatState.PlayerVictory:
                    HandleVictory(player, controller, view);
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

        private static void HandleVictory(Player player, CombatController controller, CombatView view) {
            var reward = BattleReward.Generate(controller);

            if (reward is null) {
                Console.WriteLine("Не удалось создать награду за бой.");
                return;
            }

            view.RenderRewards(reward);

            while (true) {
                Console.Write($"\nВыберите карту (1-{reward.CardOptions.Count}): ");

                if (!ConsoleInput.TryReadInteger(out var selectedIndex)) {
                    ConsoleColors.WriteLine("Некорректный ввод.", ConsoleColor.Yellow);

                    continue;
                }

                if (selectedIndex < 1 || selectedIndex > reward.CardOptions.Count) {

                    ConsoleColors.WriteLine("Некорректный выбор карты.", ConsoleColor.Yellow);

                    continue;
                }

                if (reward.ChooseCard(player, selectedIndex - 1)) {
                    ConsoleColors.WriteLine("\nНаграда получена!", ConsoleColor.Green);

                    Console.Write("Текущие монеты: ");
                    ConsoleColors.WriteLine(player.Coins.ToString(), ConsoleColor.Yellow);

                    Console.WriteLine("\nОбновлённая колода:");

                    foreach (var (cardName, count) in player.DeckComposition) {
                        Console.WriteLine($"{cardName}: {count}");
                    }

                    break;
                }

                ConsoleColors.WriteLine("Не удалось получить награду.", ConsoleColor.Yellow);
            }
        }
    }
}