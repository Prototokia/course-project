using System;
using System.Collections.Generic;
using System.Text;

namespace CourseProjectCS.Combat {
    internal interface IEffect {
        void Apply(ITarget target);

        bool IsExpired { get; }
    }
}
