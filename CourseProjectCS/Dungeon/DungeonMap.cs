using CourseProjectCS.Dungeon.Rooms;
using CourseProjectCS.Dungeon.Rooms.Shop;
using CourseProjectCS.Entities;
using CourseProjectCS.Entities.Enemies;
using System;
using System.Collections.Generic;
using System.Linq;

namespace CourseProjectCS.Dungeon {
    internal class DungeonMap {
        private const int PathCount = 4;
        private const int IntermediateLayerCount = 6;
        private const int LayerWidth = 3;

        private const int MaxEventRooms = 4;
        private const int MaxShopRooms = 3;

        private readonly List<BaseRoom> _rooms = [];

        public BaseRoom? StartRoom { get; private set; }
        public BaseRoom? FinalRoom { get; private set; }

        public BaseRoom AddRoom(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (ContainsRoom(room)) {
                throw new ArgumentException("Эта комната уже добавлена на карту.", nameof(room));
            }

            _rooms.Add(room);
            return room;
        }

        public IReadOnlyList<BaseRoom> FindAvailableRooms(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (!ContainsRoom(room)) {
                throw new ArgumentException("Комната не принадлежит этой карте.", nameof(room));
            }

            return room.ConnectedRooms.Where(connectedRoom => !connectedRoom.IsVisited).ToList();
        }

        private bool ContainsRoom(BaseRoom room) {
            return _rooms.Any(existingRoom => ReferenceEquals(existingRoom, room));
        }

        public static DungeonMap Generate() {
            var random = new Random();
            var map = new DungeonMap();

            var paths = GeneratePaths(random);

            var startRoom = map.AddRoom(new CombatRoom(EnemyFactory.CreateRandomEnemies(random)));

            map.StartRoom = startRoom;

            var intermediateRooms = CreateIntermediateRooms(map, paths, random);

            var preBossRoom = map.AddRoom(new RestRoom());

            var finalRoom = map.AddRoom(new CombatRoom(new List<Enemy> { EnemyFactory.Create("final-boss") }));

            map.FinalRoom = finalRoom;

            ConnectPaths(startRoom, preBossRoom, intermediateRooms, paths);

            preBossRoom.ConnectTo(finalRoom);

            return map;
        }

        private static List<int[]> GeneratePaths(Random random) {
            var paths = new List<int[]>();

            while (paths.Count < PathCount) {
                var path = new int[IntermediateLayerCount];

                path[0] = random.Next(LayerWidth);

                for (int layer = 1; layer < IntermediateLayerCount; layer++) {
                    var minPosition = Math.Max(0, path[layer - 1] - 1);
                    var maxPosition = Math.Min(LayerWidth - 1, path[layer - 1] + 1);

                    path[layer] = random.Next(minPosition, maxPosition + 1);
                }

                var isDuplicate = paths.Any(existingPath => existingPath.SequenceEqual(path));

                if (!isDuplicate) {
                    paths.Add(path);
                }
            }

            return paths;
        }

        private static BaseRoom?[,] CreateIntermediateRooms(DungeonMap map, List<int[]> paths, Random random) {
            var usedPositions = new bool[IntermediateLayerCount, LayerWidth];

            foreach (var path in paths) {
                for (var layer = 0; layer < IntermediateLayerCount; layer++) {
                    usedPositions[layer, path[layer]] = true;
                }
            }

            var rooms = new BaseRoom?[IntermediateLayerCount, LayerWidth];

            var eventRoomCount = 0;
            var shopRoomCount = 0;

            for (var layer = 0; layer < IntermediateLayerCount; layer++) {
                for (var position = 0; position < LayerWidth; position++) {
                    if (!usedPositions[layer, position]) {
                        continue;
                    }

                    var room = CreateRandomRoom(ref eventRoomCount, ref shopRoomCount, random);

                    rooms[layer, position] = map.AddRoom(room);
                }
            }

            return rooms;
        }

        private static BaseRoom CreateRandomRoom(ref int eventRoomCount, ref int shopRoomCount, Random random) {
            var weights = new[] {
                50,
                25,
                eventRoomCount < MaxEventRooms ? 15 : 0,
                shopRoomCount < MaxShopRooms ? 10 : 0
            };

            var totalWeight = weights.Sum();
            var roll = random.NextDouble() * totalWeight;

            for (int i = 0; i < weights.Length; i++) {
                if (roll < weights[i]) {
                    switch (i) {
                        case 0:
                            return new CombatRoom(
                                EnemyFactory.CreateRandomEnemies(random));
                        case 1:
                            return new RestRoom();

                        case 2:
                            eventRoomCount++;
                            return new EventRoom();

                        case 3:
                            shopRoomCount++;
                            return new ShopRoom();
                    }
                }

                roll -= weights[i];
            }

            throw new InvalidOperationException("Не удалось создать комнату.");
        }

        private static void ConnectPaths(BaseRoom startRoom, BaseRoom preBossRoom, BaseRoom?[,] intermediateRooms, List<int[]> paths) {
            foreach (var path in paths) {
                var previousRoom = startRoom;

                for (int layer = 0; layer < IntermediateLayerCount; layer++) {
                    var currentRoom = intermediateRooms[layer, path[layer]];

                    if (currentRoom is null) {
                        throw new InvalidOperationException("Не удалось найти комнату на пути.");
                    }

                    previousRoom.ConnectTo(currentRoom);
                    previousRoom = currentRoom;
                }

                previousRoom.ConnectTo(preBossRoom);
            }
        }
    }
}