#pragma once
//
// Created by cppearl on 8.11.2026.
//
#include "fundamentals.hpp"
#include "intern/vec4.inl"

namespace rdn
{
	using i8vec2 = intern::vec2<int8>;
	using i16vec2 = intern::vec2<int16>;
	using i32vec2 = intern::vec2<int32>;
	using i64vec2 = intern::vec2<int64>;

	using ui8vec2 = intern::vec2<uint8>;
	using ui16vec2 = intern::vec2<uint16>;
	using ui32vec2 = intern::vec2<uint32>;
	using ui64vec2 = intern::vec2<uint64>;

	using f16vec2 = intern::vec2<float16>;
	using f32vec2 = intern::vec2<float32>;
	using f64vec2 = intern::vec2<float64>;

	using i8vec3 = intern::vec3<int8>;
	using i16vec3 = intern::vec3<int16>;
	using i32vec3 = intern::vec3<int32>;
	using i64vec3 = intern::vec3<int64>;

	using ui8vec3 = intern::vec3<uint8>;
	using ui16vec3 = intern::vec3<uint16>;
	using ui32vec3 = intern::vec3<uint32>;
	using ui64vec3 = intern::vec3<uint64>;

	using f16vec3 = intern::vec3<float16>;
	using f32vec3 = intern::vec3<float32>;
	using f64vec3 = intern::vec3<float64>;

	using i8vec4 = intern::vec4<int8>;
	using i16vec4 = intern::vec4<int16>;
	using i32vec4 = intern::vec4<int32>;
	using i64vec4 = intern::vec4<int64>;

	using ui8vec4 = intern::vec4<uint8>;
	using ui16vec4 = intern::vec4<uint16>;
	using ui32vec4 = intern::vec4<uint32>;
	using ui64vec4 = intern::vec4<uint64>;

	using f16vec4 = intern::vec4<float16>;
	using f32vec4 = intern::vec4<float32>;
	using f64vec4 = intern::vec4<float64>;
}