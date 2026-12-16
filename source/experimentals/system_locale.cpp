//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/system_locale.hpp>
#include <locale>

using rph::LanguageLocale;

LanguageLocale LanguageLocale::detect()
{
	const auto locale_name = std::locale("").name();
	if (locale_name == "*")
	{
		return {};
	}
	const auto locale_name_sub = locale_name.substr(0, 2);
	return LanguageLocale({ locale_name_sub[0], locale_name_sub[1] });
}