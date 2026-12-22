using CourseProjectCS.Entities;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Dungeon.Rooms {
    internal abstract class BaseRoom {
        private readonly List<BaseRoom> _connectedRooms = [];

        public bool IsVisited { get; private set; }

        public IReadOnlyList<BaseRoom> ConnectedRooms => _connectedRooms;

        public abstract void Interact(Player player);

        public void MarkVisited() {
            IsVisited = true;
        }

        public void ConnectTo(BaseRoom room) {
            ArgumentNullException.ThrowIfNull(room);

            if (ReferenceEquals(this, room)) {
                throw new ArgumentException("Комната не может быть соединена сама с собой.", nameof(room));
            }

            foreach (var connectedRoom in _connectedRooms) {
                if (ReferenceEquals(connectedRoom, room)) {
                    return;
                }
            }

            _connectedRooms.Add(room);
        }
    }
}