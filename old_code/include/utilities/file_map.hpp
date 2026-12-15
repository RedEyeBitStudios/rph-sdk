#pragma once
//
// Created by cppearl on 11.11.2026.
//
#include "../fundamentals.hpp"
#include <string_view>
#include "io_mode.hpp"
#include <cassert>

namespace rdn::utilities
{
	class MappedFile final
	{
	private:
		psize		size = 0;
		uint8*		vhandle = nullptr;
		void*		handle = nullptr;
#ifndef _NDEBUG
		ModeIO		io_mode_debug;
#endif

		void nativeOpen(std::string_view path, ModeIO mode);
		void nativeClose();
		void nativeExtend(std::span<uint8> data);
	public:
		MappedFile() = delete;
		MappedFile(std::string_view path, ModeIO mode);
		~MappedFile();

		MappedFile(const MappedFile&) = delete;
		MappedFile(MappedFile&&) noexcept;
		MappedFile& operator=(const MappedFile&) = delete;
		MappedFile& operator=(MappedFile&&) noexcept;

		[[nodiscard]] std::span<const uint8> data() const;
		[[nodiscard]] std::span<uint8> data();
		void pushData(std::span<uint8> data);

		template<typename T>
		void pushData(T data)
		{
			this->pushData(std::span(&data, sizeof(T)));
		}
	};
}