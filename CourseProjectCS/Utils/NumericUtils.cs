using System;
using System.Collections.Generic;
using System.Numerics;
using System.Text;

namespace CourseProjectCS.Utils {
    internal static class NumericUtils {
            public static T ScaleByPercent<T>(T value, double percentage) where T : INumber<T> {

                if (!double.IsFinite(percentage) || percentage < 0.0) {
                    throw new ArgumentOutOfRangeException(nameof(percentage), "Процент должен быть конечным и неотрицательным.");
                }

                var result = double.CreateChecked(value) * (percentage / 100.0);

                if (!double.IsFinite(result)) {
                    throw new OverflowException("Переполнение при расчёте процентов.");
                }

                var isIntegral = typeof(T).GetInterfaces().Any(type => type.IsGenericType && type.GetGenericTypeDefinition() == typeof(IBinaryInteger<>));

                if (isIntegral) {
                    result = Math.Floor(result);
                }

                return T.CreateChecked(result);
            }
    }
}
