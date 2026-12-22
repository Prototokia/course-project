using CourseProjectCS.Cards;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using CourseProjectCS.Events;
using CourseProjectCS.UI;
using CourseProjectCS.Utils;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Dungeon.Rooms {
    internal sealed class EventRoom : BaseRoom {
        public override void Interact(Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (IsVisited) {
                Console.WriteLine("Эта комната событий уже посещена.");
                return;
            }

            MarkVisited();

            var randomEvent = EventFactory.CreateRandom();
            var statusMessage = string.Empty;

            while (!randomEvent.IsCompleted) {
                RenderHeader(player, randomEvent, "ДОСТУПНЫЕ ВАРИАНТЫ");

                var availableOptions = randomEvent.FindAvailableOptions(player);

                if (availableOptions.Count == 0) {
                    Console.WriteLine("Нет доступных вариантов события.");
                    return;
                }

                for (int i = 0; i < availableOptions.Count; i++) {
                    var option = randomEvent.Options[availableOptions[i]];
                    Console.WriteLine($"[{i + 1}] {option.Description}");
                }

                if (!string.IsNullOrEmpty(statusMessage)) {
                    ConsoleColors.WriteLine($"\n{statusMessage}", ConsoleColor.Yellow);

                    statusMessage = string.Empty;
                }

                Console.Write("\nВыберите вариант: ");

                if (!ConsoleInput.TryReadInteger(out var choice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (choice < 1 || choice > availableOptions.Count) {
                    statusMessage = "Недопустимый вариант.";
                    continue;
                }

                int optionIndex = availableOptions[choice - 1];
                var selectedOption = randomEvent.Options[optionIndex];

                int? cardIndex = null;

                if (selectedOption.RequiresCardSelection) {
                    if (player.Deck.Count == 0) {
                        Console.WriteLine("Ваша колода пуста.");
                        return;
                    }

                    while (true) {
                        RenderHeader(player, randomEvent, "ВАША КОЛОДА");

                        for (int i = 0; i < player.Deck.Count; i++) {
                            PrintCard(i, player.Deck[i]);
                        }

                        Console.WriteLine("[0] Отмена");
                        Console.Write("\nВыберите карту: ");

                        if (!ConsoleInput.TryReadInteger(out var cardChoice)) {
                            statusMessage = "Некорректный ввод.";
                            continue;
                        }

                        if (cardChoice == 0) {
                            statusMessage = "Выбор карты отменён.";
                            break;
                        }

                        if (cardChoice < 1 || cardChoice > player.Deck.Count) {
                            statusMessage = "Некорректный выбор карты.";
                            continue;
                        }

                        cardIndex = cardChoice - 1;
                        break;
                    }

                    if (!cardIndex.HasValue) {
                        continue;
                    }
                }

                var action = randomEvent.SelectOption(optionIndex, player, cardIndex);

                if (!action.HasValue) {
                    statusMessage = "Не удалось выполнить вариант события.";
                    continue;
                }

                switch (action.Value) {
                    case EventAction.None:
                        RenderEventCompleted(player);
                        return;

                    case EventAction.StartWitchCombat:
                        StartWitchCombat(player);
                        return;

                    case EventAction.CardReward:
                        ShowCardReward(player);
                        return;
                }
            }
        }

        private static void StartWitchCombat(Player player) {
            var enemies = new List<Enemy> {
                EnemyFactory.Create("witch")
            };

            var combatRoom = new CombatRoom(enemies);
            combatRoom.Interact(player);
        }

        private static void ShowCardReward(Player player) {
            var cardOptions = CardFactory.CreateRandomSelection(3);

            if (cardOptions.Count == 0) {
                Console.WriteLine("Не удалось создать награду.");
                return;
            }

            var statusMessage = string.Empty;

            while (true) {
                ConsoleColors.Clear();

                var border = new string('=', 78);

                ConsoleColors.WriteLine(border, ConsoleColor.Cyan);
                ConsoleColors.WriteLine("                         СОКРОВИЩА", ConsoleColor.Yellow);
                ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

                Console.WriteLine("\nВыберите одну карту для добавления в колоду:\n");

                for (int i = 0; i < cardOptions.Count; i++) {
                    PrintCard(i, cardOptions[i]);
                }

                if (!string.IsNullOrEmpty(statusMessage)) {
                    ConsoleColors.WriteLine(statusMessage, ConsoleColor.Yellow);
                    statusMessage = string.Empty;
                }

                Console.Write($"\nВыберите карту (1-{cardOptions.Count}): ");

                if (!ConsoleInput.TryReadInteger(out var cardChoice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (cardChoice < 1 || cardChoice > cardOptions.Count) {
                    statusMessage = "Некорректный выбор карты.";
                    continue;
                }

                var selectedCard = cardOptions[cardChoice - 1];

                player.AddCardToDeck(selectedCard);

                ConsoleColors.WriteLine("\nКарта добавлена в колоду!", ConsoleColor.Green);

                Console.WriteLine($"Размер колоды: {player.Deck.Count}");

                return;
            }
        }

        private static void RenderEventCompleted(Player player) {
            ConsoleColors.Clear();

            ConsoleColors.WriteLine("\nСОБЫТИЕ ЗАВЕРШЕНО!\n", ConsoleColor.Green);

            Console.WriteLine($"Здоровье игрока: {player.CurrentHealth}/{player.MaxHealth}");

            Console.Write("Монеты: ");
            ConsoleColors.WriteLine(player.Coins.ToString(), ConsoleColor.Yellow);
        }

        private static void RenderHeader(Player player, RandomEvent randomEvent, string section) {

            ConsoleColors.Clear();

            var border = new string('=', 78);

            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);
            ConsoleColors.WriteLine("                         СЛУЧАЙНОЕ СОБЫТИЕ", ConsoleColor.Magenta);

            Console.WriteLine($"                         {randomEvent.Description}");

            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

            Console.Write(
                $"\nИГРОК  Здоровье: {player.CurrentHealth}/{player.MaxHealth}" +
                "  |  Монеты: ");

            ConsoleColors.WriteLine(
                player.Coins.ToString(),
                ConsoleColor.Yellow);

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

            ConsoleColors.WriteLine($"[{index + 1}] {card.Name} | {typeName} | {card.Cost} маны", color);

            if (card.IsUpgraded) {
                ConsoleColors.WriteLine("    УЛУЧШЕНА", ConsoleColor.Green);
            }

            Console.WriteLine($"    {card.TextAbility}\n");
        }
    }
}