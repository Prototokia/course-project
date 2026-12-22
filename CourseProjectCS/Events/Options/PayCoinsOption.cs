using CourseProjectCS.Entities;

namespace CourseProjectCS.Events.Options {
    internal sealed class PayCoinsOption : IEventOption {
        private const int CoinsAmount = 40;

        public bool CanChoose(Player player) {
            return player.Coins >= CoinsAmount;
        }

        public bool RequiresCardSelection => false;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            if (!player.TrySpendCoins(CoinsAmount)) {
                return null;
            }

            return EventAction.None;
        }

        public string Description => $"Заплатить {CoinsAmount} монет";
    }
}