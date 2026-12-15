#pragma once
//
// Created by workstation on 4.10.2026.
//

#include "../video.hpp"

namespace rdn::intern
{
	using WindowTitle = std::inplace_vector<char, 48>;

	enum class E_WindowFlagSet : uint8
	{
		HIDDEN,
		TRANSPARENT_FRAMEBUFFER,
		BORDERLESS,
		FULLSCREEN,
		RESIZABLE
	};

	struct IF_Window final
	{
		std::string name;
		ui16vec2 extent;
		std::optional<ui16vec2> position;
		Display display;
		std::inplace_vector<E_WindowFlagSet, 16> window_flag_set;
		std::string_view title;
	};
}
namespace rdn
{
	using IF_VideoStack_Window = intern::IF_Window;
	using E_VideoStack_WindowFlagSet = intern::E_WindowFlagSet;
}