#pragma once
//
// Created by cppearl on 17.11.2026.
//
#include "fundamentals.hpp"
#include <string_view>
#include <array>

namespace rdn::locale
{
	using LocaleName = std::array<char, 2>;

	class SystemLocale final
	{
	private:
		LocaleName locale = { 'e', 'n' };

	public:
		SystemLocale();
		~SystemLocale() = default;

		[[nodiscard]] LocaleName get() const;
		static constexpr LocaleName PL = { 'p', 'l' };
		static constexpr LocaleName EN = { 'e', 'n' };
	};
}