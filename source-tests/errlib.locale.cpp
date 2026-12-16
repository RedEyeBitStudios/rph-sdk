//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/errlib.hpp>

int main()
{
	const auto object = rph::Exception_MissingFile({.post_msg = ": example.txt"});
	const bool is_empty = std::string_view(object.what()).empty();
	return is_empty;
}