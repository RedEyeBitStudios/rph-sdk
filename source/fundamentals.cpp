//
// Created by cppearl on 18.12.2026.
//
#include <rph/intern/fundamentals.hpp>

std::optional<std::string> rph::env(std::string_view name)
{
	const auto tmp = std::getenv(name.data());
	return tmp == nullptr ? std::nullopt : std::make_optional(tmp);
}