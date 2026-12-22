//
// Created by cppearl on 16.12.2026.
//
#ifdef __gnu_linux__
#include <../../root/include/rph/intern/system_locale.hpp>
#include <rph/intern/fundamentals.hpp>
#include <regex>
#include <cstdlib>
#include <string_view>
#include <array>
#include <optional>
#include <ranges>
#include <string>


using rph::LanguageLocale;

static std::optional<std::string> getLocale(const std::string& c_str)
{
	// Avoid recompiling regex on every call.
	static const std::regex re("([a-zA-Z]+)(?:[_.\\-@].*)?");

	if (std::smatch result; std::regex_match(c_str, result, re))
	{
		if (const auto lang = result[1].str(); lang.length() > 1 && lang.length() <= 3)
		{
			const auto low_case_str = std::ranges::transform_view(lang, [](const char a) -> char { return static_cast<char>(a >= 'A' && a <= 'Z' ?  a + ('a' - 'A') : a); });
			return std::string(low_case_str.begin(), low_case_str.end());
		}
		else
		{
			return { "en" };
		}
	}
	return std::nullopt;
}

LanguageLocale LanguageLocale::detect()
{
	constexpr auto tmp_array = std::to_array
	(
		{
			"LC_ALL",
			"LC_MESSAGES",
			"LANG"
		}
	);

	for (const auto& env_name : tmp_array)
	{
		if (const auto queried = rph::env(env_name); queried.has_value() && !std::string_view(queried.value()).empty())
		{
			if (const auto analyzed = getLocale(queried.value()); analyzed.has_value())
			{
				const auto& target = analyzed.value();
				return LanguageLocale({target.begin(), target.end()});
			}
		}
	}
	return {};
}
#endif