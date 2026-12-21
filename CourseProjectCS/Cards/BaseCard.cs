using CourseProjectCS.Combat;
using CourseProjectCS.Entities;

namespace CourseProjectCS.Cards {
    internal abstract class BaseCard {
        private const string BaseName = "Без названия";
        private const string BaseTextAbility = "Нет описания";
        private const int BaseCost = 0;
        private const int BaseValue = 0;

        private bool _isUpgraded;
        private bool _isPlayedThisCombat;

        public string Name { get; set; } = BaseName;
        public string TextAbility { get; set; } = BaseTextAbility;
        public CardType Type { get; set; } = CardType.None;
        public int Cost { get; set; } = BaseCost;
        public int Value { get; set; } = BaseValue;

        public bool IsUpgraded => _isUpgraded;
        public bool HasBeenPlayedThisCombat => _isPlayedThisCombat;

        protected BaseCard() {}

        protected BaseCard(string name, string textAbility, CardType type, int cost, int value) {
            ArgumentNullException.ThrowIfNull(name);
            ArgumentNullException.ThrowIfNull(textAbility);

            Name = name;
            TextAbility = textAbility;
            Type = type;
            Cost = cost;
            Value = value;
        }

        public bool Play(Player player, IReadOnlyList<ITarget>? targets = null) {
            ArgumentNullException.ThrowIfNull(player);

            targets ??= Array.Empty<ITarget>();

            if (!player.TrySpendMana(Cost)) {
                return false;
            }

            if (!ApplyEffect(player, targets)) {
                player.GainMana(Cost);
                return false;
            }

            _isPlayedThisCombat = true;
            return true;
        }

        public bool Upgrade() {
            if (_isUpgraded) {
                throw new InvalidOperationException($"Карта уже улучшена: {Name}");
            }

            if (!ApplyUpgrade()) {
                return false;
            }

            _isUpgraded = true;
            return true;
        }

        public void ResetCombatUsage() {
            _isPlayedThisCombat = false;
        }

        public abstract BaseCard Clone();

        public virtual string Describe() {
            return Header()
                + $"\nСпособность: {TextAbility}"
                + $"\nТип: {GetCardTypeName()}"
                + $"\nЗначение: {Value}"
                + $"\nУлучшена: {(_isUpgraded ? "да" : "нет")}";
        }

        public override string ToString() {
            return Describe();
        }

        public virtual bool RequiresTargetSelection => false;

        protected abstract bool ApplyEffect(Player player, IReadOnlyList<ITarget> targets);

        protected abstract bool ApplyUpgrade();

        protected string Header() {
            return $"{Name} [стоимость маны: {Cost}]";
        }

        protected bool IsUpgradedInternal => _isUpgraded;

        private string GetCardTypeName() {
            return Type switch {
                CardType.None => "Не указан",
                CardType.Attack => "Атака",
                CardType.Skill => "Умение",
                CardType.Talent => "Талант",
                _ => "Неизвестный тип"
            };
        }
    }
}