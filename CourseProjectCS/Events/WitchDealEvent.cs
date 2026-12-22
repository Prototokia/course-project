using CourseProjectCS.Events.Options;

namespace CourseProjectCS.Events {
    internal sealed class WitchDealEvent : RandomEvent {
        public WitchDealEvent() : base("Сделка с ведьмой") {

            AddOption(new WitchFightOption());
            AddOption(new PayCoinsOption());
        }
    }
}