using CourseProjectCS.Utils;

namespace CourseProjectCS.UI {
    internal sealed class MainMenu {
        public MainMenuChoice Run() {
            var statusMessage = string.Empty;

            while (true) {
                ConsoleColors.Clear();

                var border = new string('=', 78);

                ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

                Console.WriteLine();
                ConsoleColors.WriteLine(
                    "                         THAUMATURGE",
                    ConsoleColor.Magenta);

                ConsoleColors.WriteLine(
                    "                    КОЛОДОСТРОИТЕЛЬНЫЙ ROGUELIKE\n",
                    ConsoleColor.Cyan);

                ConsoleColors.WriteLine(border, ConsoleColor.Cyan);

                ConsoleColors.WriteLine(
                    "\n                         [1] НОВАЯ ИГРА",
                    ConsoleColor.Green);

                ConsoleColors.WriteLine(
                    "\n                         [0] ВЫХОД",
                    ConsoleColor.Red);

                ConsoleColors.WriteLine(
                    "\n             Нажмите Q в любой момент, чтобы выйти.",
                    ConsoleColor.Gray);

                if (!string.IsNullOrEmpty(statusMessage)) {
                    ConsoleColors.WriteLine(
                        $"\n{statusMessage}",
                        ConsoleColor.Yellow);

                    statusMessage = string.Empty;
                }

                Console.Write("\nВыберите действие: ");

                try {
                    if (!ConsoleInput.TryReadInteger(out var choice)) {
                        statusMessage = "Некорректный ввод.";
                        continue;
                    }

                    switch (choice) {
                        case 1:
                            return MainMenuChoice.NewGame;

                        case 0:
                            return MainMenuChoice.Exit;

                        default:
                            statusMessage = "Такого пункта меню нет.";
                            break;
                    }
                }
                catch (QuitRequest) {
                    return MainMenuChoice.Exit;
                }
            }
        }
    }
}