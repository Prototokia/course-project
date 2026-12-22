using CourseProjectCS.Entities;

namespace CourseProjectCS.Events.Options {
    internal interface IEventOption {
        bool CanChoose(Player player);

        bool RequiresCardSelection { get; }

        EventAction? Execute(Player player, int? cardIndex = null);

        string Description { get; }
    }
}