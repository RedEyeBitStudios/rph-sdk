#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <inplace_vector>
#include <string>
#include <algorithm>
#include <cassert>

namespace rph
{
	class LanguageLocale final
	{
	public:
		using Data = std::inplace_vector<char, 3>;
	private:
		Data locale = { 'e', 'n' };
	public:
		constexpr LanguageLocale() = default;
		constexpr explicit LanguageLocale(const Data& locale_str) : locale(locale_str)
		{
			assert(!locale_str.empty());
			assert
			(
				[&locale_str] -> bool
				{
					return std::ranges::none_of
					(
						locale_str,
						[](const char value)
						{
							return value >= 'A' && value <= 'Z';
						}
					);
				}()
			);
		}
		~LanguageLocale() = default;

		constexpr explicit operator std::string() const
		{
			return { this->locale.begin(), this->locale.end() };
		}
		[[nodiscard]] constexpr bool operator==(const LanguageLocale&) const = default;

		[[nodiscard]] static LanguageLocale detect();
	};

	struct E_LanguageLocales final
	{
		static constexpr LanguageLocale PL = LanguageLocale({ 'p', 'l' });
		static constexpr LanguageLocale EN = LanguageLocale({ 'e', 'n' });
	};
}
