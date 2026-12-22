using System;
using System.Collections.Generic;
using System.Linq;
using CourseProjectCS.Cards;
using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using CourseProjectCS.Utils;

namespace CourseProjectCS.UI {
    internal sealed class CombatView {
        private const int PanelWidth = 38;
        private const int PanelContentWidth = PanelWidth - 4;

        private static List<string> WrapText(string text, int width) {
            var lines = new List<string>();
            var currentLine = string.Empty;

            var words = text.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);

            foreach (var word in words) {
                if (word.Length > width) {
                    if (!string.IsNullOrEmpty(currentLine)) {
                        lines.Add(currentLine);
                        currentLine = string.Empty;
                    }

                    for (int position = 0; position < word.Length; position += width) {
                        lines.Add(word.Substring(
                            position,
                            Math.Min(width, word.Length - position)));
                    }

                    continue;
                }

                if (string.IsNullOrEmpty(currentLine)) {
                    currentLine = word;
                }
                else if (currentLine.Length + 1 + word.Length <= width) {
                    currentLine += " " + word;
                }
                else {
                    lines.Add(currentLine);
                    currentLine = word;
                }
            }

            if (!string.IsNullOrEmpty(currentLine) || lines.Count == 0) {
                lines.Add(currentLine);
            }

            return lines;
        }

        public static string DescribeEffects(IEffectReceiver receiver) {
            if (receiver.Effects.Count == 0) {
                return "Нет";
            }

            var descriptions = new List<string>();

            foreach (var effect in receiver.Effects) {
                var description = effect.Describe();

                if (effect.RemainingTurns > 0) {
                    description += $" ({effect.RemainingTurns} ход.)";
                }
                else {
                    description += " (до конца боя)";
                }

                descriptions.Add(description);
            }

            return string.Join(", ", descriptions);
        }

        private static List<string> CreateEnemyPanel(Enemy enemy,int index) {
            var lines = new List<string> {
                $"[{index + 1}] {enemy.Name}",
                $"Здоровье: {enemy.CurrentHealth}/{enemy.MaxHealth}",
                $"Блок: {enemy.Block}"
            };

            if (enemy.CurrentHealth <= 0) {
                lines.Add("ПОВЕРЖЕН");
            }
            else if (enemy.CurrentIntent is not null) {
                lines.Add($"Намерение: {enemy.CurrentIntent.Description}");
            }

            lines.Add($"Эффекты: {DescribeEffects(enemy)}");

            return lines;
        }

        private static List<string> CreateCardPanel(
            BaseCard card,
            int index) {

            var typeName = card.Type switch {
                CardType.Attack => "АТАКА",
                CardType.Skill => "НАВЫК",
                CardType.Talent => "ТАЛАНТ",
                _ => "НЕИЗВЕСТНО"
            };

            var lines = new List<string> {
                $"[{index + 1}] {card.Name}",
                $"{typeName} | {card.Cost} МАНЫ"
            };

            if (card.IsUpgraded) {
                lines.Add("УЛУЧШЕНА");
            }

            lines.Add(card.TextAbility);

            return lines;
        }

        private static ConsoleColor GetCardColor(BaseCard card) {
            return card.Type switch {
                CardType.Attack => ConsoleColor.Red,
                CardType.Skill => ConsoleColor.Blue,
                CardType.Talent => ConsoleColor.Magenta,
                _ => ConsoleColor.Gray
            };
        }

        private static void RenderPanels(IReadOnlyList<List<string>> panels, IReadOnlyList<ConsoleColor> titleColors) {
            for (int i = 0; i < panels.Count; i += 2) {
                var hasRightPanel = i + 1 < panels.Count;

                var leftLines = panels[i].SelectMany(line => WrapText(line, PanelContentWidth)).ToList();

                var rightLines = hasRightPanel ? panels[i + 1].SelectMany(line => WrapText(line, PanelContentWidth)).ToList() : [];

                int rowCount = Math.Max(leftLines.Count, rightLines.Count);
                var border = new string('-', PanelWidth - 2);

                Console.Write($"+{border}+");

                if (hasRightPanel) {
                    Console.Write($"  +{border}+");
                }

                Console.WriteLine();

                for (int row = 0; row < rowCount; row++) {
                    Console.Write("| ");

                    if (row < leftLines.Count) {
                        var line = leftLines[row];

                        if (row == 0) {
                            ConsoleColors.Write(line, titleColors[i]);
                        }
                        else {
                            Console.Write(line);
                        }

                        Console.Write(new string(' ', PanelContentWidth - line.Length));
                    }
                    else {
                        Console.Write(new string(' ', PanelContentWidth));
                    }

                    Console.Write(" |");

                    if (hasRightPanel) {
                        Console.Write("  | ");

                        if (row < rightLines.Count) {
                            var line = rightLines[row];

                            if (row == 0) {
                                ConsoleColors.Write(line, titleColors[i + 1]);
                            }
                            else {
                                Console.Write(line);
                            }

                            Console.Write(new string(' ', PanelContentWidth - line.Length));
                        }
                        else {
                            Console.Write(new string(' ', PanelContentWidth));
                        }

                        Console.Write(" |");
                    }

                    Console.WriteLine();
                }

                Console.Write($"+{border}+");

                if (hasRightPanel) {
                    Console.Write($"  +{border}+");
                }

                Console.WriteLine("\n");
            }
        }

        public void RenderCombatScreen(Player player, IReadOnlyList<Enemy> enemies, int round, bool canPlayerAct, string statusMessage = "") {

            ConsoleColors.Clear();

            ConsoleColors.WriteLine(
                $"============================== БОЙ | ХОД {round} ==============================",
                ConsoleColor.Cyan);

            Console.WriteLine();

            var healthColor = player.CurrentHealth <= player.MaxHealth / 4
                ? ConsoleColor.Red : player.CurrentHealth <= player.MaxHealth / 2
                    ? ConsoleColor.Yellow
                    : ConsoleColor.Green;

            Console.Write("ИГРОК  Здоровье: ");
            ConsoleColors.Write(
                $"{player.CurrentHealth}/{player.MaxHealth}",
                healthColor);

            Console.Write("     Мана: ");
            ConsoleColors.Write(
                $"{player.CurrentMana}/{player.MaxMana}",
                ConsoleColor.Blue);

            Console.Write("     Блок: ");
            ConsoleColors.WriteLine(
                player.CurrentBlock.ToString(),
                ConsoleColor.Cyan);

            var playerEffects = $"Эффекты: {DescribeEffects(player)}";

            foreach (var line in WrapText(playerEffects, PanelWidth * 2 + 2)) {
                Console.WriteLine(line);
            }

            Console.WriteLine();

            ConsoleColors.WriteLine("ПРОТИВНИКИ\n", ConsoleColor.Red);

            var enemyPanels = new List<List<string>>();
            var enemyColors = new List<ConsoleColor>();

            for (int i = 0; i < enemies.Count; i++) {
                var enemy = enemies[i];

                enemyPanels.Add(CreateEnemyPanel(enemy, i));

                enemyColors.Add(enemy.CurrentHealth > 0 ? ConsoleColor.Red : ConsoleColor.Gray);
            }

            RenderPanels(enemyPanels, enemyColors);

            if (!string.IsNullOrEmpty(statusMessage)) {
                ConsoleColors.WriteLine(statusMessage, ConsoleColor.Yellow);
                Console.WriteLine();
            }

            if (!canPlayerAct) {
                ConsoleColors.WriteLine("ВЫ ОГЛУШЕНЫ! Ваш ход пропущен.", ConsoleColor.Red);

                Console.WriteLine();
                return;
            }

            ConsoleColors.WriteLine("ВАША РУКА\n", ConsoleColor.Green);

            var cardPanels = new List<List<string>>();
            var cardColors = new List<ConsoleColor>();

            for (int i = 0; i < player.Hand.Count; i++) {
                var card = player.Hand[i];

                cardPanels.Add(CreateCardPanel(card, i));
                cardColors.Add(GetCardColor(card));
            }

            if (cardPanels.Count == 0) {
                Console.WriteLine("В руке нет карт.\n");
            }
            else {
                RenderPanels(cardPanels, cardColors);
            }

            Console.WriteLine("[0] Завершить ход\n");
        }

        public void RenderTargetSelection(IReadOnlyList<Enemy> enemies) {
            ConsoleColors.Clear();

            ConsoleColors.WriteLine(
                "======================= ВЫБОР ЦЕЛИ =======================",
                ConsoleColor.Cyan);

            Console.WriteLine();

            var panels = new List<List<string>>();
            var colors = new List<ConsoleColor>();

            for (int i = 0; i < enemies.Count; i++) {
                var enemy = enemies[i];

                if (enemy.CurrentHealth <= 0) {
                    continue;
                }

                panels.Add(CreateEnemyPanel(enemy, i));
                colors.Add(ConsoleColor.Red);
            }

            RenderPanels(panels, colors);

            Console.WriteLine("[0] Отмена\n");
        }

        public void RenderCombatResult(CombatState state) {
            ConsoleColors.Clear();

            ConsoleColors.WriteLine(
                "============================== БОЙ ЗАВЕРШЁН ==============================",
                ConsoleColor.Cyan);

            Console.WriteLine();

            if (state == CombatState.PlayerVictory) {
                ConsoleColors.WriteLine(
                    "ПОБЕДА! Все противники повержены.",
                    ConsoleColor.Green);
            }
            else if (state == CombatState.PlayerDefeat) {
                ConsoleColors.WriteLine(
                    "ПОРАЖЕНИЕ! Вы проиграли бой.",
                    ConsoleColor.Red);

                Console.WriteLine("Награда не получена.");
            }
            else {
                ConsoleColors.WriteLine(
                    "Бой не завершён.",
                    ConsoleColor.Yellow);
            }
        }

        public void RenderRewards(BattleReward reward) {
            Console.WriteLine();

            ConsoleColors.WriteLine("НАГРАДА ЗА БОЙ\n", ConsoleColor.Yellow);

            Console.Write("Монеты: ");
            ConsoleColors.WriteLine(
                reward.Coins.ToString(),
                ConsoleColor.Yellow);

            Console.WriteLine();

            var cardPanels = new List<List<string>>();
            var cardColors = new List<ConsoleColor>();

            for (int i = 0; i < reward.CardOptions.Count; i++) {
                var card = reward.CardOptions[i];

                cardPanels.Add(CreateCardPanel(card, i));
                cardColors.Add(GetCardColor(card));
            }

            RenderPanels(cardPanels, cardColors);
        }
    }
}