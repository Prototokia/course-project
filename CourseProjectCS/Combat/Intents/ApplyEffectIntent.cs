using CourseProjectCS.Combat.Effects;
using CourseProjectCS.Entities.Enemies;
using System;

namespace CourseProjectCS.Combat.Intents {
    internal sealed class ApplyEffectIntent : IIntent {
        private readonly Func<BaseEffect> _effectFactory;
        private readonly string _description;

        public ApplyEffectIntent(string description, Func<BaseEffect> effectFactory) {
            ArgumentException.ThrowIfNullOrWhiteSpace(description);
            ArgumentNullException.ThrowIfNull(effectFactory);

            _description = description;
            _effectFactory = effectFactory;
        }

        public void Execute(Enemy enemy, ITarget target) {
            if (target is not IEffectReceiver effectReceiver) {
                throw new ArgumentException("Цель должна реализовывать IEffectReceiver.", nameof(target));
            }

            var effect = _effectFactory();

            if (effect is null) {
                throw new InvalidOperationException("Фабрика эффектов вернула null.");
            }

            effectReceiver.AddEffect(effect);
        }

        public string Description => _description;
    }
}
