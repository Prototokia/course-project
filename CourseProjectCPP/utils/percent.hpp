#pragma once

#include <cmath>
#include <concepts>
#include <limits>
#include <stdexcept>

namespace utils
{
	template <typename T>
	concept Numeric = std::integral<T> || std::floating_point<T>;

	template <Numeric T>
	double Percent(T part, T whole)
	{
		if (whole == 0)
		{
			throw std::invalid_argument("Zero divison");
		}

		return (static_cast<double>(part) / static_cast<double>(whole)) * 100.0;
	}

	template <Numeric T>
	T ScaleByPercent(T value, double percentage)
	{
		if (!std::isfinite(percentage) || percentage < 0.0)
		{
			throw std::invalid_argument("Invalid percentage.");
		}

		long double result = static_cast<long double>(value) * static_cast<long double>(percentage) / 100.0L;

		if (!std::isfinite(result))
		{
			throw std::overflow_error("Percentage calculation overflow.");
		}

		if constexpr (std::integral<T>)
		{
			result = std::floor(result);
		}

		if (result > static_cast<long double>(std::numeric_limits<T>::max()) || result < static_cast<long double>(std::numeric_limits<T>::lowest()))
		{
			throw std::overflow_error("Percentage result overflow.");
		}

		return static_cast<T>(result);
	}
}