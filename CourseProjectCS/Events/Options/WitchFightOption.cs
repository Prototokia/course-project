using CourseProjectCS.Entities;

namespace CourseProjectCS.Events.Options {
    internal sealed class WitchFightOption : IEventOption {
        public bool CanChoose(Player player) {
            return true;
        }

        public bool RequiresCardSelection => false;

        public EventAction? Execute(Player player, int? cardIndex = null) {
            return EventAction.StartWitchCombat;
        }

        public string Description => "Вступить в бой с ведьмой";
    }
}