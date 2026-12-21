using CourseProjectCS.Entities.Enemies;
using System.Collections.Generic;
using System.Linq;

namespace CourseProjectCS.Combat.Intents {
    internal sealed class CompositeIntent : IIntent {
        private readonly List<IIntent> _intents = [];

        public void AddIntent(IIntent? intent) {
            if (intent is null) {
                return;
            }

            _intents.Add(intent);
        }

        public void Execute(Enemy enemy, ITarget target) {
            foreach (var intent in _intents) {
                intent.Execute(enemy, target);
            }
        }

        public string Description {
            get {
                if (_intents.Count == 0) {
                    return "Нет действий";
                }

                return string.Join(" + ", _intents.Select(intent => intent.Description));
            }
        }
    }
}