using CourseProjectCS.Cards;
using CourseProjectCS.Dungeon.Rooms;
using CourseProjectCS.Entities;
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

            var removeCardChoice = _catalog.Offers.Count + 1;
            var statusMessage = string.Empty;

            while (true) {
                RenderHeader(player, "ДОСТУПНЫЕ ПРЕДЛОЖЕНИЯ");

                for (var i = 0; i < _catalog.Offers.Count; i++) {
                    var offer = _catalog.Offers[i];

                    Console.WriteLine();
                    PrintCard(i, offer.Card);

                    Console.WriteLine(
                        $"Цена: {offer.Price} монет | Остаток: {offer.Stock}");

                    if (!offer.IsInStock) {
                        Console.WriteLine("НЕТ В НАЛИЧИИ");
                    }
                    else if (player.Coins < offer.Price) {
                        Console.WriteLine("НЕДОСТАТОЧНО МОНЕТ");
                    }
                }

                Console.WriteLine("----------------------------------------");

                Console.WriteLine(
                    $"[{removeCardChoice}] Удалить карту из колоды " +
                    $"| {ShopCatalog.CardRemovalPrice} монет");

                Console.WriteLine("[0] Покинуть магазин");

                if (!string.IsNullOrEmpty(statusMessage)) {
                    Console.WriteLine();
                    Console.WriteLine(statusMessage);
                    statusMessage = string.Empty;
                }

                Console.Write("\nВыберите действие: ");

                var input = Console.ReadLine();

                if (input is null) {
                    return;
                }

                if (!int.TryParse(input, out var choice)) {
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
            Console.Clear();

            var border = new string('=', 78);

            Console.WriteLine(border);
            Console.WriteLine("                         МАГАЗИН ТОРГОВЦА");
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

            Console.WriteLine($"    {card.TextAbility}");
        }

        private string RemoveCard(Player player) {
            if (player.Deck.Count == 0) {
                return "Ваша колода пуста.";
            }

            var statusMessage = string.Empty;

            while (true) {
                RenderHeader(player, "ВАША КОЛОДА");

                for (var i = 0; i < player.Deck.Count; i++) {
                    PrintCard(i, player.Deck[i]);
                    Console.WriteLine();
                }

                Console.WriteLine("----------------------------------------");

                Console.WriteLine(
                    $"Стоимость удаления карты: " +
                    $"{ShopCatalog.CardRemovalPrice} монет");

                if (!string.IsNullOrEmpty(statusMessage)) {
                    Console.WriteLine();
                    Console.WriteLine(statusMessage);
                    statusMessage = string.Empty;
                }

                Console.WriteLine("[0] Отмена");
                Console.Write("\nВыберите карту для удаления: ");

                var input = Console.ReadLine();

                if (input is null) {
                    return "Удаление карты отменено.";
                }

                if (!int.TryParse(input, out var choice)) {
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