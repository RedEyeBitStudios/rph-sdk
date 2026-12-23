//
// Created by cppearl on 16.12.2026.
//
#include <rph/intern/exception.hpp>
#include <cassert>
#include <vector>

int main()
{
	const auto test0 = rph::Exception_MissingFile("true").id() == std::string_view("MISSING_FILE");
	assert(test0);

	std::vector<char> buffer(512, '\0');
	rph::Exception_MissingFile("true").constructMessage("Generic message", buffer);
	const auto test1 = std::string(buffer.data()) == std::string_view("Generic message: true");
	assert(test1);

	const auto test2 = !rph::Exception_MissingFile("true").getStackTrace().empty();
	assert(test2);

	return !(test0 && test1 && test2);
}
