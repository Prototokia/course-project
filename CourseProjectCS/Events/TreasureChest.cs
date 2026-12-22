using CourseProjectCS.Events.Options;

namespace CourseProjectCS.Events {
    internal sealed class TreasureChestEvent : RandomEvent {
        public TreasureChestEvent() : base("Сундук с сокровищами") {

            AddOption(new CardRewardOption());
            AddOption(new GainCoinsOption());
        }
    }
}