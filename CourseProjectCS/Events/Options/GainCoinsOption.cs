using CourseProjectCS.Entities;

namespace CourseProjectCS.Events.Options {
    internal sealed class GainCoinsOption : IEventOption {
        private const int CoinsAmount = 50;

        public bool CanChoose(Player player) {
            return true;
        }

        public bool RequiresCardSelection => false;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            player.GainCoins(CoinsAmount);

            return EventAction.None;
        }

        public string Description => $"Получить {CoinsAmount} монет";
    }
}