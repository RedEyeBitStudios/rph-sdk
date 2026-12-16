#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <rph/rph.hpp>
#include <array>

namespace rph
{
	class LanguageLocale final
	{
	public:
		using Data = std::array<char, 2>;
	private:
		Data locale = { 'e', 'n' };
	public:
		constexpr LanguageLocale() = default;
		constexpr explicit LanguageLocale(Data locale_str)
		{
			this->locale = locale_str;
		}
		~LanguageLocale() = default;

		constexpr explicit operator std::string() const
		{
			return { this->locale.begin(), this->locale.end() };
		}

		[[nodiscard]] static LanguageLocale detect();
	};

	[[nodiscard]] constexpr bool operator==(const LanguageLocale& lhs, const LanguageLocale& rhs)
	{
		return static_cast<std::string>(lhs) == static_cast<std::string>(rhs);
	}

	struct E_LanguageLocales final
	{
		static constexpr LanguageLocale PL = LanguageLocale({ 'p', 'l' });
		static constexpr LanguageLocale EN = LanguageLocale({ 'e', 'n' });
	};
}