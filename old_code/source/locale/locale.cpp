//
// Created by cppearl on 18.11.2026.
//
#include <rdn/locale.hpp>
#include <locale>
#include <algorithm>

using rdn::locale::SystemLocale;

SystemLocale::SystemLocale()
{
	const auto locale_name = std::locale("").name();
	const auto locale_name_sub = locale_name.substr(0, 2);

	std::ranges::copy(locale_name_sub.begin(), locale_name_sub.end(), this->locale.begin());
}
rdn::locale::LocaleName SystemLocale::get() const
{
	return this->locale;
}
