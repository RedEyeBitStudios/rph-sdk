//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/errlib.hpp>
#include <cstdlib>
#include <cassert>

int main()
{
	unsetenv("LC_ALL");
	unsetenv("LC_MESSAGES");
	unsetenv("LANG");
	const bool test0 = std::string_view(rph::Exception_MissingFile({.post_msg = ": example.txt"}).what()) == std::string_view("File is missing: example.txt");
	assert(test0);

	unsetenv("RPH_SDK_PATH");
	const bool test1 = std::string_view(rph::Exception_MissingFile({.post_msg = ": example.txt"}).what()) == std::string_view("<invalid-msg>");
	assert(test1);

	return !(test0 && test1);
}