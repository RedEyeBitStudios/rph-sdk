#pragma once
//
// Created by cppearl on 18.12.2026.
//
#include "fundamentals.hpp"
#include <string_view>
#include <algorithm>

namespace rph
{
	template<psize N>
	class FixedString
	{
	public:
		char data[N]{};

		constexpr FixedString(const char (&str)[N]) noexcept
		{
			std::copy_n(str, N, data);
		}
		constexpr explicit operator std::string_view() const noexcept
		{
			return { data, N - 1 };
		}

		constexpr bool operator==(const FixedString&) const = default;
	};
}