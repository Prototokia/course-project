using System;
using System.Collections.Generic;
using CourseProjectCS.Dungeon.Rooms;
using CourseProjectCS.Dungeon.Rooms.Shop;
using CourseProjectCS.Entities;
using CourseProjectCS.Game;
using CourseProjectCS.Utils;

namespace CourseProjectCS.UI {
    internal sealed class DungeonView {
        private const int PanelWidth = 37;
        private const int PanelContentWidth = PanelWidth - 4;

        public void RenderAvailableRooms(
            Player player,
            IReadOnlyList<BaseRoom> availableRooms,
            BaseRoom? finalRoom,
            string statusMessage = "") {

            ConsoleColors.Clear();

            var border = new string('=', 78);

            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

            Console.WriteLine();
            ConsoleColors.WriteLine(
                "                         ПОДЗЕМЕЛЬЕ",
                ConsoleColor.Magenta);

            ConsoleColors.WriteLine(
                "                       ВЫБЕРИТЕ ПУТЬ\n",
                ConsoleColor.Cyan);

            ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

            var healthColor = player.CurrentHealth <= player.MaxHealth / 4
                ? ConsoleColor.Red
                : player.CurrentHealth <= player.MaxHealth / 2
                    ? ConsoleColor.Yellow
                    : ConsoleColor.Green;

            Console.Write("ИГРОК  Здоровье: ");
            ConsoleColors.Write(
                $"{player.CurrentHealth}/{player.MaxHealth}",
                healthColor);

            Console.Write("  |  Монеты: ");
            ConsoleColors.Write(player.Coins.ToString(), ConsoleColor.Yellow);

            Console.WriteLine($"  |  Колода: {player.Deck.Count} карт\n");

            ConsoleColors.WriteLine(
                "ДОСТУПНЫЕ КОМНАТЫ\n",
                ConsoleColor.Cyan);

            var panels = new List<List<string>>();
            var panelColors = new List<ConsoleColor>();

            for (var i = 0; i < availableRooms.Count; i++) {
                var room = availableRooms[i];

                string roomName;
                string description;
                ConsoleColor color;

                if (ReferenceEquals(room, finalRoom)) {
                    roomName = "ФИНАЛЬНЫЙ БОСС";
                    description = "Последнее испытание.";
                    color = ConsoleColor.Red;
                }
                else {
                    switch (room) {
                        case CombatRoom:
                            roomName = "БОЙ";
                            description = "Победите врагов и получите награду.";
                            color = ConsoleColor.Red;
                            break;

                        case EventRoom:
                            roomName = "СОБЫТИЕ";
                            description = "Вас ждёт неожиданная встреча.";
                            color = ConsoleColor.Magenta;
                            break;

                        case ShopRoom:
                            roomName = "МАГАЗИН";
                            description = "Купите карты или удалите одну.";
                            color = ConsoleColor.Yellow;
                            break;

                        case RestRoom:
                            roomName = "ОТДЫХ";
                            description = "Восстановите здоровье или улучшите карту.";
                            color = ConsoleColor.Green;
                            break;

                        default:
                            roomName = "НЕИЗВЕСТНО";
                            description = "Неизвестный тип комнаты.";
                            color = ConsoleColor.Gray;
                            break;
                    }
                }

                panels.Add([
                    $"[{i + 1}] {roomName}",
                    description
                ]);

                panelColors.Add(color);
            }

            RenderPanels(panels, panelColors);

            if (!string.IsNullOrEmpty(statusMessage)) {
                ConsoleColors.WriteLine(statusMessage, ConsoleColor.Yellow);
                Console.WriteLine();
            }

            Console.Write("Выберите комнату (Q — выход): ");
        }

        private static void RenderPanels(
            IReadOnlyList<List<string>> panels,
            IReadOnlyList<ConsoleColor> titleColors) {

            for (var i = 0; i < panels.Count; i += 2) {
                var hasRightPanel = i + 1 < panels.Count;
                var panelBorder = new string('-', PanelWidth - 2);

                Console.Write($"+{panelBorder}+");

                if (hasRightPanel) {
                    Console.Write($"  +{panelBorder}+");
                }

                Console.WriteLine();

                var rowCount = hasRightPanel
                    ? Math.Max(panels[i].Count, panels[i + 1].Count)
                    : panels[i].Count;

                for (var row = 0; row < rowCount; row++) {
                    Console.Write("| ");

                    if (row < panels[i].Count) {
                        var line = panels[i][row];

                        if (row == 0) {
                            ConsoleColors.Write(line, titleColors[i]);
                        }
                        else {
                            Console.Write(line);
                        }

                        Console.Write(new string(
                            ' ',
                            Math.Max(0, PanelContentWidth - line.Length)));
                    }
                    else {
                        Console.Write(new string(' ', PanelContentWidth));
                    }

                    Console.Write(" |");

                    if (hasRightPanel) {
                        Console.Write("  | ");

                        if (row < panels[i + 1].Count) {
                            var line = panels[i + 1][row];

                            if (row == 0) {
                                ConsoleColors.Write(line, titleColors[i + 1]);
                            }
                            else {
                                Console.Write(line);
                            }

                            Console.Write(new string(
                                ' ',
                                Math.Max(0, PanelContentWidth - line.Length)));
                        }
                        else {
                            Console.Write(new string(' ', PanelContentWidth));
                        }

                        Console.Write(" |");
                    }

                    Console.WriteLine();
                }

                Console.Write($"+{panelBorder}+");

                if (hasRightPanel) {
                    Console.Write($"  +{panelBorder}+");
                }

                Console.WriteLine("\n");
            }
        }

        public void RenderRunSummary(Player player, RunState state) {
            ConsoleColors.Clear();

            ConsoleColors.WriteLine(
                "============================== ЗАБЕГ ЗАВЕРШЁН ==============================",
                ConsoleColor.Cyan);

            Console.WriteLine();

            Console.WriteLine(
                $"Здоровье: {player.CurrentHealth}/{player.MaxHealth}");

            Console.Write("Монеты: ");
            ConsoleColors.WriteLine(player.Coins.ToString(), ConsoleColor.Yellow);

            switch (state) {
                case RunState.Victory:
                    ConsoleColors.WriteLine(
                        "\nПОБЕДА! Финальный босс побеждён!",
                        ConsoleColor.Green);
                    break;

                case RunState.Defeat:
                    ConsoleColors.WriteLine(
                        "\nПОРАЖЕНИЕ! Ваше приключение окончено.",
                        ConsoleColor.Red);
                    break;

                case RunState.Abandoned:
                    ConsoleColors.WriteLine(
                        "\nЗАБЕГ ПРЕРВАН. Вы покинули приключение.",
                        ConsoleColor.Yellow);
                    break;
            }
        }
    }
}