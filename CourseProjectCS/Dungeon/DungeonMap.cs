using CourseProjectCS.Dungeon.Rooms;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Dungeon {
    internal class DungeonMap {
        private readonly List<BaseRoom> _rooms = [];

        public BaseRoom? StartRoom { get; private set; }
        public BaseRoom? FinalRoom { get; private set; }

        public BaseRoom AddRoom(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (ContainsRoom(room)) {
                throw new ArgumentException("Комната уже принадлежит этой карте.", nameof(room));
            }

            _rooms.Add(room);

            return room;
        }

        public IReadOnlyList<BaseRoom> FindAvailableRooms(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (!ContainsRoom(room)) {
                throw new ArgumentException("Комната не принадлежит этой карте.", nameof(room));
            }

            var availableRooms = new List<BaseRoom>();

            foreach (var connectedRoom in room.ConnectedRooms) {
                if (ContainsRoom(connectedRoom) && !connectedRoom.IsVisited) {
                    availableRooms.Add(connectedRoom);
                }
            }

            return availableRooms;
        }

        private bool ContainsRoom(BaseRoom room) {
            foreach (var ownedRoom in _rooms) {
                if (ReferenceEquals(ownedRoom, room)) {
                    return true;
                }
            }

            return false;
        }

        public void SetStartRoom(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (!ContainsRoom(room)) {
                throw new ArgumentException("Стартовая комната не принадлежит этой карте.", nameof(room));
            }

            StartRoom = room;
        }

        public void SetFinalRoom(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (!ContainsRoom(room)) {
                throw new ArgumentException("Финальная комната не принадлежит этой карте.", nameof(room));
            }

            FinalRoom = room;
        }
    }
}