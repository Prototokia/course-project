using CourseProjectCS.Cards;
using CourseProjectCS.Dungeon.Rooms;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using CourseProjectCS.Events;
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

                for (var i = 0; i < availableOptions.Count; i++) {
                    var option = randomEvent.Options[availableOptions[i]];

                    Console.WriteLine($"[{i + 1}] {option.Description}");
                }

                if (!string.IsNullOrEmpty(statusMessage)) {
                    Console.WriteLine($"\n{statusMessage}");
                    statusMessage = string.Empty;
                }

                Console.Write("\nВыберите вариант: ");

                var input = Console.ReadLine();

                if (input is null) {
                    return;
                }

                if (!int.TryParse(input, out var choice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (choice < 1 || choice > availableOptions.Count) {
                    statusMessage = "Недопустимый вариант.";
                    continue;
                }

                var optionIndex = availableOptions[choice - 1];
                var selectedOption = randomEvent.Options[optionIndex];

                int? cardIndex = null;

                if (selectedOption.RequiresCardSelection) {
                    if (player.Deck.Count == 0) {
                        Console.WriteLine("Ваша колода пуста.");
                        return;
                    }

                    while (true) {
                        RenderHeader(player, randomEvent, "ВАША КОЛОДА");

                        for (var i = 0; i < player.Deck.Count; i++) {
                            PrintCard(i, player.Deck[i]);
                        }

                        Console.WriteLine("[0] Отмена");
                        Console.Write("\nВыберите карту: ");

                        input = Console.ReadLine();

                        if (input is null) {
                            return;
                        }

                        if (!int.TryParse(input, out var cardChoice)) {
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
                Console.Clear();

                var border = new string('=', 78);

                Console.WriteLine(border);
                Console.WriteLine("                         СОКРОВИЩА");
                Console.WriteLine(border);

                Console.WriteLine("\nВыберите одну карту для добавления в колоду:\n");

                for (var i = 0; i < cardOptions.Count; i++) {
                    PrintCard(i, cardOptions[i]);
                }

                if (!string.IsNullOrEmpty(statusMessage)) {
                    Console.WriteLine(statusMessage);
                    statusMessage = string.Empty;
                }

                Console.Write(
                    $"\nВыберите карту (1-{cardOptions.Count}): ");

                var input = Console.ReadLine();

                if (input is null) {
                    return;
                }

                if (!int.TryParse(input, out var cardChoice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (cardChoice < 1 || cardChoice > cardOptions.Count) {
                    statusMessage = "Некорректный выбор карты.";
                    continue;
                }

                var selectedCard = cardOptions[cardChoice - 1];

                player.AddCardToDeck(selectedCard);

                Console.WriteLine("\nКарта добавлена в колоду!");
                Console.WriteLine($"Размер колоды: {player.Deck.Count}");

                return;
            }
        }

        private static void RenderEventCompleted(Player player) {
            Console.Clear();

            Console.WriteLine("\nСОБЫТИЕ ЗАВЕРШЕНО!\n");
            Console.WriteLine( $"Здоровье игрока: {player.CurrentHealth}/{player.MaxHealth}");

            Console.WriteLine($"Монеты: {player.Coins}");
        }

        private static void RenderHeader(
            Player player,
            RandomEvent randomEvent,
            string section) {

            Console.Clear();

            var border = new string('=', 78);

            Console.WriteLine(border);
            Console.WriteLine("                         СЛУЧАЙНОЕ СОБЫТИЕ");
            Console.WriteLine($"                         {randomEvent.Description}");
            Console.WriteLine(border);

            Console.WriteLine(
                $"\nИГРОК  Здоровье: {player.CurrentHealth}/{player.MaxHealth}" +
                $"  |  Монеты: {player.Coins}\n");

            Console.WriteLine(section);
            Console.WriteLine();
        }

        private static void PrintCard(int index, BaseCard card) {
            var typeName = card.Type switch {
                CardType.Attack => "АТАКА",
                CardType.Skill => "НАВЫК",
                CardType.Talent => "ТАЛАНТ",
                _ => "НЕИЗВЕСТНО"
            };

            Console.WriteLine(
                $"[{index + 1}] {card.Name} | {typeName} | {card.Cost} маны");

            if (card.IsUpgraded) {
                Console.WriteLine("    УЛУЧШЕНА");
            }

            Console.WriteLine($"    {card.TextAbility}\n");
        }
    }
}