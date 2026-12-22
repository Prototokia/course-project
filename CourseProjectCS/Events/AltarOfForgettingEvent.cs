using CourseProjectCS.Events.Options;

namespace CourseProjectCS.Events {
    internal sealed class AltarOfForgettingEvent : RandomEvent {
        public AltarOfForgettingEvent() : base("Алтарь забвения") {

            AddOption(new RemoveCardOption(0, "Удалить карту из колоды"));

            AddOption(new NothingOption());
        }
    }
}