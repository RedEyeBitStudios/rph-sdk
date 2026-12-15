#pragma once
//
// Created by cppearl on 9.11.2026.
//
#include "../fundamentals.hpp"
#include <span>

namespace rdn::utilities
{
	class VirtualMap final
	{
	private:
		uint8* handle = nullptr;
		psize bytes_extent = 0;

		void nativeOpen();
		void nativeResize(psize bytes_extent);
		void nativeClose();
	public:
		VirtualMap() = delete;
		VirtualMap(psize start_bytes_extent);
		VirtualMap(const VirtualMap&) = delete;
		VirtualMap(VirtualMap&&) noexcept;
		VirtualMap& operator=(const VirtualMap&) = delete;
		VirtualMap& operator=(VirtualMap&&) noexcept;
		~VirtualMap();

		[[nodiscard]] std::span<uint8> memory();
		[[nodiscard]] std::span<const uint8> memory() const;
		void extend(psize bytes_extent);
	};
}