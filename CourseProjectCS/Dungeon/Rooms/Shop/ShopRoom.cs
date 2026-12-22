using CourseProjectCS.Cards;
using CourseProjectCS.Entities;
using CourseProjectCS.UI;
using CourseProjectCS.Utils;
using System;

namespace CourseProjectCS.Dungeon.Rooms.Shop {
    internal sealed class ShopRoom : BaseRoom {
        private readonly ShopCatalog _catalog = new();

        public override void Interact(Player player) {
            ArgumentNullException.ThrowIfNull(player);

            if (IsVisited) {
                Console.WriteLine("Этот магазин уже посещён.");
                return;
            }

            MarkVisited();

            int removeCardChoice = _catalog.Offers.Count + 1;
            var statusMessage = string.Empty;

            while (true) {
                RenderHeader(player, "ДОСТУПНЫЕ ПРЕДЛОЖЕНИЯ");

                for (int i = 0; i < _catalog.Offers.Count; i++) {
                    var offer = _catalog.Offers[i];

                    Console.WriteLine();
                    PrintCard(i, offer.Card);

                    Console.Write("Цена: ");
                    ConsoleColors.Write(offer.Price.ToString(), ConsoleColor.Yellow);

                    Console.Write(" монет | Остаток: ");
                    Console.WriteLine(offer.Stock);

                    if (!offer.IsInStock) {
                        ConsoleColors.WriteLine("НЕТ В НАЛИЧИИ", ConsoleColor.Red);
                    }
                    else if (player.Coins < offer.Price) {
                        ConsoleColors.WriteLine("НЕДОСТАТОЧНО МОНЕТ", ConsoleColor.Red);
                    }
                }

                ConsoleColors.WriteLine("----------------------------------------", ConsoleColor.Gray);

                Console.Write($"[{removeCardChoice}] Удалить карту из колоды | ");

                ConsoleColors.WriteLine($"{ShopCatalog.CardRemovalPrice} монет", ConsoleColor.Yellow);

                Console.WriteLine("[0] Покинуть магазин");

                if (!string.IsNullOrEmpty(statusMessage)) {
                    Console.WriteLine();

                    ConsoleColors.WriteLine(statusMessage, ConsoleColor.Yellow);

                    statusMessage = string.Empty;
                }

                Console.Write("\nВыберите действие: ");

                if (!ConsoleInput.TryReadInteger(out var choice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (choice == 0) {
                    Console.WriteLine("Вы покинули магазин.");
                    return;
                }

                if (choice >= 1 && choice <= _catalog.Offers.Count) {
                    var offer = _catalog.Offers[choice - 1];

                    if (!offer.IsInStock) {
                        statusMessage = "Это предложение больше недоступно.";
                    }
                    else if (player.Coins < offer.Price) {
                        statusMessage = "Недостаточно монет.";
                    }
                    else if (_catalog.TryPurchase(choice - 1, player)) {
                        statusMessage = "Карта успешно приобретена!";
                    }
                    else {
                        statusMessage = "Не удалось совершить покупку.";
                    }

                    continue;
                }

                if (choice == removeCardChoice) {
                    statusMessage = RemoveCard(player);
                    continue;
                }

                statusMessage = "Недопустимый выбор.";
            }
        }

        private static void RenderHeader(Player player, string section) {
            ConsoleColors.Clear();

            var border = new string('=', 78);

            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

            ConsoleColors.WriteLine("                         МАГАЗИН ТОРГОВЦА", ConsoleColor.Yellow);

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

            ConsoleColors.WriteLine($"[{index + 1}] {card.Name} | {typeName} | {card.Cost} маны", color);

            if (card.IsUpgraded) {
                ConsoleColors.WriteLine("    УЛУЧШЕНА", ConsoleColor.Green);
            }

            Console.WriteLine($"    {card.TextAbility}");
        }

        private string RemoveCard(Player player) {
            if (player.Deck.Count == 0) {
                return "Ваша колода пуста.";
            }

            var statusMessage = string.Empty;

            while (true) {
                RenderHeader(player, "ВАША КОЛОДА");

                for (int i = 0; i < player.Deck.Count; i++) {
                    PrintCard(i, player.Deck[i]);
                    Console.WriteLine();
                }

                ConsoleColors.WriteLine("----------------------------------------", ConsoleColor.Gray);

                Console.Write("Стоимость удаления карты: ");

                ConsoleColors.WriteLine($"{ShopCatalog.CardRemovalPrice} монет", ConsoleColor.Yellow);

                if (!string.IsNullOrEmpty(statusMessage)) {
                    Console.WriteLine();

                    ConsoleColors.WriteLine(
                        statusMessage,
                        ConsoleColor.Yellow);

                    statusMessage = string.Empty;
                }

                Console.WriteLine("[0] Отмена");
                Console.Write("\nВыберите карту для удаления: ");

                if (!ConsoleInput.TryReadInteger(out var choice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (choice == 0) {
                    return "Удаление карты отменено.";
                }

                if (choice < 1 || choice > player.Deck.Count) {
                    statusMessage = "Неверный выбор карты.";
                    continue;
                }

                if (player.Coins < ShopCatalog.CardRemovalPrice) {
                    statusMessage = "Недостаточно монет.";
                    continue;
                }

                if (_catalog.TryRemoveCard(choice - 1, player)) {
                    return "Карта успешно удалена!";
                }

                statusMessage = "Не удалось удалить карту.";
            }
        }
    }
}