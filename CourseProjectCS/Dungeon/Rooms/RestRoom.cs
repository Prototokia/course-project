using CourseProjectCS.Cards;
using CourseProjectCS.Entities;
using CourseProjectCS.UI;
using CourseProjectCS.Utils;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Dungeon.Rooms {
    internal sealed class RestRoom : BaseRoom {
        private const int HealPercent = 30;

        public override void Interact(Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (IsVisited) {
                Console.WriteLine("Вы уже использовали это место отдыха.");
                return;
            }

            MarkVisited();

            var upgradeableCardIndices = new List<int>();

            for (var i = 0; i < player.Deck.Count; i++) {
                if (!player.Deck[i].IsUpgraded) {
                    upgradeableCardIndices.Add(i);
                }
            }

            var canHeal = player.CurrentHealth < player.MaxHealth;
            var canUpgrade = upgradeableCardIndices.Count > 0;

            if (!canHeal && !canUpgrade) {
                ConsoleColors.Clear();
                Console.WriteLine("Здесь нечего делать.");
                return;
            }

            var statusMessage = string.Empty;

            while (true) {
                RenderHeader(player, "ДОСТУПНЫЕ ДЕЙСТВИЯ");

                if (canHeal) {
                    Console.WriteLine($"[1] Восстановить здоровье | {HealPercent}% от максимального здоровья");
                }

                if (canUpgrade) {
                    Console.WriteLine($"[2] Улучшить карту | Доступно карт: {upgradeableCardIndices.Count}");
                }

                Console.WriteLine("\n[0] Покинуть комнату");

                if (!string.IsNullOrEmpty(statusMessage)) {
                    ConsoleColors.WriteLine($"\n{statusMessage}", ConsoleColor.Yellow);

                    statusMessage = string.Empty;
                }

                Console.Write("\nВыберите действие: ");

                if (!ConsoleInput.TryReadInteger(out var choice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (choice == 0) {
                    Console.WriteLine("Вы покинули место отдыха.");
                    return;
                }

                if (choice == 1 && canHeal) {
                    var healAmount = Math.Max(1, player.MaxHealth * HealPercent / 100);

                    var previousHealth = player.CurrentHealth;

                    player.Heal(healAmount);

                    var restoredHealth = player.CurrentHealth - previousHealth;

                    RenderHeader(player, "ОТДЫХ ЗАВЕРШЁН");

                    ConsoleColors.WriteLine("Здоровье восстановлено!", ConsoleColor.Green);

                    Console.WriteLine($"Восстановлено: {restoredHealth} HP");

                    Console.WriteLine($"Текущее здоровье: {player.CurrentHealth}/{player.MaxHealth}");

                    return;
                }

                if (choice == 2 && canUpgrade) {
                    var upgradeStatus = UpgradeCard(
                        player,
                        upgradeableCardIndices);

                    if (upgradeStatus is null) {
                        statusMessage = "Улучшение карты отменено.";
                        continue;
                    }

                    if (upgradeStatus.Value) {
                        return;
                    }

                    statusMessage = "Не удалось улучшить карту.";
                    continue;
                }

                statusMessage = "Недопустимое действие.";
            }
        }

        private static bool? UpgradeCard(Player player, IReadOnlyList<int> upgradeableCardIndices) {
            var statusMessage = string.Empty;

            while (true) {
                RenderHeader(player, "КАРТЫ ДЛЯ УЛУЧШЕНИЯ");

                for (var i = 0; i < upgradeableCardIndices.Count; i++) {
                    var index = upgradeableCardIndices[i];
                    var cardToPrint = player.Deck[index];

                    PrintCard(i, cardToPrint);
                }

                if (!string.IsNullOrEmpty(statusMessage)) {
                    ConsoleColors.WriteLine(statusMessage, ConsoleColor.Yellow);
                    statusMessage = string.Empty;
                }

                Console.WriteLine("[0] Отмена");
                Console.Write("\nВыберите карту для улучшения: ");

                if (!ConsoleInput.TryReadInteger(out var cardChoice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (cardChoice == 0) {
                    return null;
                }

                if (cardChoice < 1 || cardChoice > upgradeableCardIndices.Count) {
                    statusMessage = "Некорректный выбор карты.";
                    continue;
                }

                var deckIndex = upgradeableCardIndices[cardChoice - 1];
                var card = player.Deck[deckIndex];

                if (card.IsUpgraded) {
                    statusMessage = "Эту карту больше нельзя улучшить.";
                    continue;
                }

                if (card.Upgrade()) {
                    RenderHeader(player, "УЛУЧШЕНИЕ ЗАВЕРШЕНО");

                    ConsoleColors.WriteLine("Карта успешно улучшена!\n", ConsoleColor.Green);

                    PrintCard(cardChoice - 1, card);

                    return true;
                }

                statusMessage = "Не удалось улучшить карту.";
            }
        }

        private static void RenderHeader(Player player, string section) {
            ConsoleColors.Clear();

            var border = new string('=', 78);

            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);
            ConsoleColors.WriteLine("                         МЕСТО ОТДЫХА", ConsoleColor.Green);
            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

            Console.Write($"\nИГРОК  Здоровье: {player.CurrentHealth}/{player.MaxHealth}" + "  |  Монеты: ");

            ConsoleColors.WriteLine(player.Coins.ToString(), ConsoleColor.Yellow);

            ConsoleColors.WriteLine(section, ConsoleColor.Cyan);
            Console.WriteLine();
        }

        private static void PrintCard(int index, BaseCard card) {
            var typeName = card.Type switch {
                CardType.Attack => "АТАКА",
                CardType.Skill => "НАВЫК",
                CardType.Talent => "ТАЛАНТ",
                _ => "НЕИЗВЕСТНО"
            };

            var color = card.Type switch {
                CardType.Attack => ConsoleColor.Red,
                CardType.Skill => ConsoleColor.Blue,
                CardType.Talent => ConsoleColor.Magenta,
                _ => ConsoleColor.Gray
            };

            ConsoleColors.WriteLine( $"[{index + 1}] {card.Name} | {typeName} | {card.Cost} маны", color);

            if (card.IsUpgraded) {
                ConsoleColors.WriteLine("    УЛУЧШЕНА", ConsoleColor.Green);
            }

            Console.WriteLine($"    {card.TextAbility}\n");
        }
    }
}