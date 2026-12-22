using System;
using CourseProjectCS.Cards;
using CourseProjectCS.Dungeon;
using CourseProjectCS.Dungeon.Rooms;
using CourseProjectCS.Entities;
using CourseProjectCS.UI;

namespace CourseProjectCS.Game {
    internal sealed class GameSession {
        private const int StartingHealth = 100;
        private const int StartingMana = 3;
        private const int StartingCoins = 0;

        private const int StartingManaRayCount = 5;
        private const int StartingBarrierCount = 5;

        private readonly Player _player = new(StartingHealth, StartingMana, StartingCoins);

        private DungeonMap? _dungeonMap;
        private BaseRoom? _currentRoom;

        public Player Player => _player;

        public RunState State { get; private set; } = RunState.NotStarted;

        public void StartNewGame() {
            if (State != RunState.NotStarted) {
                throw new InvalidOperationException("Игровой забег уже был запущен.");
            }

            var dungeonMap = DungeonMap.Generate();

            var startRoom = dungeonMap.StartRoom ?? throw new InvalidOperationException("В подземелье отсутствует начальная комната.");

            for (int i = 0; i < StartingManaRayCount; i++) {
                _player.AddCardToDeck(CardFactory.Create("mana-ray"));
            }

            for (int i = 0; i < StartingBarrierCount; i++) {
                _player.AddCardToDeck(CardFactory.Create("barrier"));
            }

            _dungeonMap = dungeonMap;
            _currentRoom = startRoom;

            State = RunState.InProgress;
        }

        public void Run() {
            if (State == RunState.NotStarted) {
                throw new InvalidOperationException("Игровой забег ещё не был запущен.");
            }

            if (State != RunState.InProgress) {
                return;
            }

            var dungeonMap = _dungeonMap ?? throw new InvalidOperationException("Карта подземелья не создана.");

            var view = new DungeonView();

            try {
                while (State == RunState.InProgress) {
                    var currentRoom = _currentRoom ?? throw new InvalidOperationException("Текущая комната не задана.");

                    currentRoom.Interact(_player);
                    currentRoom.MarkVisited();

                    if (_player.CurrentHealth <= 0) {
                        State = RunState.Defeat;
                        break;
                    }

                    if (ReferenceEquals(currentRoom, dungeonMap.FinalRoom)) {
                        if (currentRoom is not CombatRoom combatRoom) {
                            throw new InvalidOperationException("Финальная комната не является боевой.");
                        }

                        if (combatRoom.IsCleared) {
                            State = RunState.Victory;
                            break;
                        }
                    }

                    _currentRoom = ChooseNextRoom(
                        view,
                        dungeonMap,
                        currentRoom);
                }
            }
            catch (QuitRequest) {
                State = RunState.Abandoned;
            }
            finally {
                view.RenderRunSummary(_player, State);
            }
        }

        private BaseRoom ChooseNextRoom(DungeonView view, DungeonMap dungeonMap, BaseRoom currentRoom) {
            var availableRooms = dungeonMap.FindAvailableRooms(currentRoom);

            if (availableRooms.Count == 0) {
                throw new InvalidOperationException("Нет доступных комнат для продолжения забега.");
            }

            var statusMessage = string.Empty;

            while (true) {
                view.RenderAvailableRooms(_player, availableRooms, dungeonMap.FinalRoom, statusMessage);

                statusMessage = string.Empty;

                if (!ConsoleInput.TryReadInteger(out var choice)) {
                    statusMessage = "Некорректный ввод.";
                    continue;
                }

                if (choice < 1 || choice > availableRooms.Count) {
                    statusMessage = "Некорректный выбор комнаты.";
                    continue;
                }

                return availableRooms[choice - 1];
            }
        }
    }
}