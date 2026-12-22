using CourseProjectCS.Cards;
using CourseProjectCS.Combat;
using CourseProjectCS.Entities;
using CourseProjectCS.Exceptions;
using CourseProjectCS.Game;
using CourseProjectCS.Policies;
using CourseProjectCS.Shop;
using CourseProjectCS.UI;
using CourseProjectCS.Utils;
using System.Collections.Generic;
using System.IO;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using CardCollection = System.Collections.Generic.List<CourseProjectCS.Cards.BaseCard>;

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
