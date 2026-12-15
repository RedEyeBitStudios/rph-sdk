#pragma once
//
// Created by workstation on 14.09.2026.
//
#include "fundamentals.hpp"
#include <inplace_vector>

namespace rdn
{
	struct IF_AvailableDisplayRect final
	{
		ui16vec2 pos;
		ui16vec2 extent;
	};
	struct IF_FullscreenDisplay final
	{
		ui16vec2 extent;
		uint16 refresh_rate;
	};

	class Display final
	{
	private:
		uint16 id = 0;
	public:
		Display() = default;
		~Display() = default;

		[[nodiscard]] IF_AvailableDisplayRect availableRect() const;
		[[nodiscard]] std::span<IF_FullscreenDisplay> supportedFullscreenDisplayModes() const;
		[[nodiscard]] IF_FullscreenDisplay systemMode() const;
		[[nodiscard]] std::string_view name() const;
	};

	class Window final
	{
	private:
		void* id = nullptr;
	public:
		Window() = default;
		~Window() = default;

		void switchVisibility() const;
		void setTitle(std::string_view title) const;
		void minimize() const;
		void maximize() const;
		void switchFullscreen() const;
		void switchDisplayMode(IF_FullscreenDisplay mode) const;
		void sync() const;
		void requestAttention() const;
		void requestBufferSwap() const;
		void resize(ui16vec2 extent) const;
		void setPosition(ui16vec2 pos) const;
	};

	class I_Video final
	{
	public:
		[[nodiscard]] static std::vector<Display> enumerateDisplays();
		[[nodiscard]] static Window window(std::string_view name);
	};
}