using System;
using System.Collections.Generic;
using CourseProjectCS.Cards;
using CourseProjectCS.Dungeon;
using CourseProjectCS.Dungeon.Rooms;
using CourseProjectCS.Dungeon.Rooms.Shop;
using CourseProjectCS.Entities;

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

                    var availableRooms = dungeonMap.FindAvailableRooms(currentRoom);

                    if (availableRooms.Count == 0) {
                        throw new InvalidOperationException("Нет доступных комнат для продолжения забега.");
                    }

                    var nextRoom = ChooseNextRoom(availableRooms);

                    if (nextRoom is null) {
                        State = RunState.Abandoned;
                        break;
                    }

                    _currentRoom = nextRoom;
                }
            }
            finally {
                ShowRunSummary();
            }
        }

        private BaseRoom? ChooseNextRoom(IReadOnlyList<BaseRoom> availableRooms) {
            while (true) {
                Console.WriteLine();
                Console.WriteLine($"Здоровье: {_player.CurrentHealth}/{_player.MaxHealth}");
                Console.WriteLine($"Монеты: {_player.Coins}");
                Console.WriteLine();
                Console.WriteLine("Доступные комнаты:");

                for (int i = 0; i < availableRooms.Count; i++) {
                    Console.WriteLine($"{i + 1}. {GetRoomName(availableRooms[i])}");
                }

                Console.WriteLine();
                Console.Write("Выберите комнату (Q — выйти): ");

                var input = Console.ReadLine();

                if (input is null ||input.Trim().Equals("q", StringComparison.OrdinalIgnoreCase)) {

                    return null;
                }

                if (!int.TryParse(input, out var choice) || choice < 1 || choice > availableRooms.Count) {

                    Console.WriteLine("Некорректный выбор комнаты.");
                    continue;
                }

                return availableRooms[choice - 1];
            }
        }

        private static string GetRoomName(BaseRoom room) {
            return room switch {
                CombatRoom => "Боевая комната",
                EventRoom => "Событие",
                ShopRoom => "Магазин",
                RestRoom => "Комната отдыха",
                _ => "Неизвестная комната"
            };
        }

        private void ShowRunSummary() {
            Console.WriteLine();
            Console.WriteLine("================================ ЗАБЕГ ЗАВЕРШЁН ================================");
            Console.WriteLine();
            Console.WriteLine($"Здоровье: {_player.CurrentHealth}/{_player.MaxHealth}");
            Console.WriteLine($"Монеты: {_player.Coins}");

            switch (State) {
                case RunState.Victory:
                    Console.WriteLine();
                    Console.WriteLine("ПОБЕДА! Финальный босс побеждён!");
                    break;

                case RunState.Defeat:
                    Console.WriteLine();
                    Console.WriteLine("ПОРАЖЕНИЕ! Ваше приключение окончено.");
                    break;

                case RunState.Abandoned:
                    Console.WriteLine();
                    Console.WriteLine("ЗАБЕГ ПРЕРВАН. Вы покинули приключение.");
                    break;
            }
        }
    }
}
