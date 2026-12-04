using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Cards {
    internal abstract record CardSearchCriteria;

    internal sealed record NameSearchCriteria(string Name) : CardSearchCriteria;

    internal sealed record TypeSearchCriteria(CardType Type) : CardSearchCriteria;
}
