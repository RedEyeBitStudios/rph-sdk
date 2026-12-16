//
// Created by cppearl on 16.12.2026.
//
#include <rph/intern/env.hpp>

[[nodiscard]] static rph::env::EnvironmentEntry checkForEnv(std::string_view env_name)
{
	const auto tmp = std::getenv(env_name.data());
	return tmp == nullptr ? std::nullopt : std::make_optional(tmp);
}

const rph::env::EnvironmentEntry rph::env::RPH_SDK_PATH = checkForEnv("RPH_SDK_PATH");