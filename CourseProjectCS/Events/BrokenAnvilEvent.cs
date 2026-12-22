using CourseProjectCS.Events.Options;

namespace CourseProjectCS.Events {
    internal sealed class BrokenAnvilEvent : RandomEvent {
        public BrokenAnvilEvent() : base("Сломанная наковальня") {

            AddOption(new RemoveCardOption(10, "Удалить карту из колоды и потерять 10 здоровья"));

            AddOption(new UpgradeRandomCardOption());

            AddOption(new NothingOption());
        }
    }
}