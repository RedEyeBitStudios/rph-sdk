#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <optional>
#include <string>

namespace rph::env
{
	using EnvironmentEntry = std::optional<std::string>;
	
	extern const EnvironmentEntry RPH_SDK_PATH;
}