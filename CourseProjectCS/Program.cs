using CourseProjectCS.Game;
using CourseProjectCS.UI;


namespace CourseProjectCS {
    internal class Program {
        static void Main(string[] args) {
            var mainMenu = new MainMenu();

            if (mainMenu.Run() != MainMenuChoice.NewGame) {
                return;
            }

            var gameSession = new GameSession();

            gameSession.StartNewGame();
            gameSession.Run();
        }
    }
}
