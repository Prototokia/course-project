using CourseProjectCS.Entities;
using CourseProjectCS.Events.Options;
using System;
using System.Collections.Generic;

namespace CourseProjectCS.Events {
    internal class RandomEvent {
        private readonly string _description;
        private readonly List<IEventOption> _options = [];

        private bool _isCompleted;

        public string Description => _description;

        public bool IsCompleted => _isCompleted;

        public IReadOnlyList<IEventOption> Options => _options;

        public RandomEvent(string description) {
            ArgumentException.ThrowIfNullOrEmpty(description);

            _description = description;
        }

        public void AddOption(IEventOption option) {
            if (_isCompleted) {
                throw new InvalidOperationException(
                    "Нельзя добавлять варианты в завершённое событие.");
            }

            ArgumentNullException.ThrowIfNull(option);

            _options.Add(option);
        }

        public IReadOnlyList<int> FindAvailableOptions(Player player) {
            ArgumentNullException.ThrowIfNull(player);

            var availableOptions = new List<int>();

            if (_isCompleted) {
                return availableOptions;
            }

            for (var i = 0; i < _options.Count; i++) {
                if (_options[i].CanChoose(player)) {
                    availableOptions.Add(i);
                }
            }

            return availableOptions;
        }

        public EventAction? SelectOption(int optionIndex, Player player, int? cardIndex = null) {
            ArgumentNullException.ThrowIfNull(player);

            if (_isCompleted ||
                optionIndex < 0 ||
                optionIndex >= _options.Count) {
                return null;
            }

            var option = _options[optionIndex];

            if (!option.CanChoose(player) || option.RequiresCardSelection != cardIndex.HasValue) {
                return null;
            }

            var action = option.Execute(player, cardIndex);

            if (!action.HasValue) {
                return null;
            }

            _isCompleted = true;

            return action;
        }
    }
}