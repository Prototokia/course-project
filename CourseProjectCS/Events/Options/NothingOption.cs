using CourseProjectCS.Entities;

namespace CourseProjectCS.Events.Options {
    internal sealed class NothingOption : IEventOption {
        public bool CanChoose(Player player) {
            return true;
        }

        public bool RequiresCardSelection => false;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            return EventAction.None;
        }

        public string Description => "Ничего не делать";
    }
}