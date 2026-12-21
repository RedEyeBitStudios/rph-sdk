//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/exception.hpp>
#include <cassert>

int main()
{
	const auto test0 = rph::Exception_MissingFile("true", false).id() == std::string_view("MISSING_FILE");
	assert(test0);

	const auto test1 = rph::Exception_MissingFile("true", false).constructMessage("Generic message") == std::string_view("Generic message: true");
	assert(test1);

	const auto test2 = !rph::Exception_MissingFile("true", true).getStackTrace().empty();
	assert(test2);

	const auto test3 = rph::Exception_MissingFile("true", false).getStackTrace().empty();
	assert(test3);

	return !(test0 && test1 && test2 && test3);
}
