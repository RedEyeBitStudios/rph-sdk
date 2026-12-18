//
// Created by cppearl on 18.12.2026.
//
#include <rph/intern/fundamentals.hpp>
#include <cassert>
#include <cstdlib>

std::optional<std::string> rph::env(const char* name)
{
	assert(name != nullptr);
	const auto tmp = std::getenv(name);
	return tmp == nullptr ? std::nullopt : std::make_optional(tmp);
}