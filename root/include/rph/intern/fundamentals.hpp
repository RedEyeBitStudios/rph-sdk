#pragma once
//
// Created by workstation on 4.09.2026.
//
#pragma once
#include <stdfloat>
#include <chrono>
#include <cstdint>
#include <cstddef>

using float16 	= std::float16_t;
using float32 	= std::float32_t;
using float64 	= std::float64_t;
using uint8 	= uint8_t;
using uint16 	= uint16_t;
using uint32 	= uint32_t;
using uint64 	= uint64_t;
using int8 		= int8_t;
using int16		= int16_t;
using int32 	= int32_t;
using int64 	= int64_t;
using psize     = size_t;

#define RPH_SDK_VERSION_1_0 1

#include <optional>
#include <string>

namespace rph
{
	[[nodiscard]] std::optional<std::string> env(std::string_view name);
}