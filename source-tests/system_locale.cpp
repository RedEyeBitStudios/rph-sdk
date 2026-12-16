//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/system_locale.hpp>

int main()
{
	// Disable optimization within this variable due to volatile.
	const volatile auto lang = rph::LanguageLocale::detect();
	return 0;
}