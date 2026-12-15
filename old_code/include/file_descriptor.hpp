#pragma once
//
// Created by cppearl on 13.11.2026.
//
#include "fundamentals.hpp"
#include <bitset>
#include <flat_set>
#include <expected>
#include <string_view>
#include "errlib.hpp"

namespace rdn::fd
{
	using NativeFD = psize;
	static constexpr NativeFD INVALID_FD = 0;

	enum class E_ModeIO : uint8
	{
		WRITE_ONLY,
		CREATE_AT_ACCESS
	};

	class ModeIO final
	{
	private:
		std::bitset<8>	mode_mask;
	public:
		ModeIO() = default;
		ModeIO(std::initializer_list<E_ModeIO> modes);
		explicit ModeIO(const std::flat_set<E_ModeIO>& modes);
		[[nodiscard]] uint8 mask() const;
		[[nodiscard]] bool checkFlag(E_ModeIO flag) const;

		~ModeIO() = default;
	};

	class FileDescriptor final
	{
	private:
		ModeIO			mode_io;
		NativeFD		native_handle = INVALID_FD;

	public:
		FileDescriptor() = delete;
		explicit FileDescriptor(std::string_view path, ModeIO mode = {});
		FileDescriptor(const FileDescriptor&) = delete;
		FileDescriptor(FileDescriptor&& rv) noexcept;
		FileDescriptor& operator=(const FileDescriptor&) = delete;
		FileDescriptor& operator=(FileDescriptor&& rv) noexcept;
		~FileDescriptor();

		void open(std::string_view path, ModeIO mode);
		void close() const;
		[[nodiscard]] std::expected<void, errlib::Exception_NoAvailableMemory> write(std::span<uint8> buffer) const;
		[[nodiscard]] std::vector<uint8> read(psize bytes_count) const;
		[[nodiscard]] ModeIO mode() const;
	};
}