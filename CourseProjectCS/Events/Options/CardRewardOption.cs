using CourseProjectCS.Entities;

namespace CourseProjectCS.Events.Options {
    internal sealed class CardRewardOption : IEventOption {
        public bool CanChoose(Player player) {
            return true;
        }

        public bool RequiresCardSelection => false;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            return EventAction.CardReward;
        }

        public string Description => "Получить 3 карты на выбор";
    }
}