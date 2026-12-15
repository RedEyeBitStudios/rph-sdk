//
// Created by cppearl on 17.11.2026.
//
#include <rdn/errlib.hpp>

int main()
{
	const rdn::errlib::Exception_FileOpenFailure example_exception("");
	const auto msg = decltype(example_exception)::locale();
	return (msg.empty());
}