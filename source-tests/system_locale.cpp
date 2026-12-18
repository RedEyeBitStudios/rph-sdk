//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/system_locale.hpp>
#include <cassert>
#include <cstdlib>

int main()
{

	setenv("LC_ALL", "C", true);
	const bool test0 = (rph::LanguageLocale::detect() == rph::E_LanguageLocales::EN);
	assert(test0);
	unsetenv("LC_ALL");
	setenv("LC_MESSAGES", "POSIX", true);
	const bool test1 = (rph::LanguageLocale::detect() == rph::E_LanguageLocales::EN);
	assert(test1);
	unsetenv("LC_MESSAGES");
	unsetenv("LANG");
	const bool test2 = (rph::LanguageLocale::detect() == rph::E_LanguageLocales::EN);
	assert(test2);
	setenv("LANG", "pl_PL.UTF-8", true);
	const bool test3 = (rph::LanguageLocale::detect() == rph::E_LanguageLocales::PL);
	assert(test3);

	return !(test0 && test1 && test2 && test3);
}