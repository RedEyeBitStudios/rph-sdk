#pragma once
//
// Created by cppearl on 23.12.2026.
//
#include <rph/intern/fundamentals.hpp>
#include <rph/intern/exception.hpp>
#include <filesystem>
#include <bitset>
#include <flat_set>
#include <expected>

namespace rph
{
	using Exception_FileEOF = ExceptionTemplate<std::string, {"FILE_EOF" }, { "{}: {}" }>;
	using Exception_FileWriteFailure = ExceptionTemplate<std::string, {"FILE_WRITE_FAILURE" }, { "{}: {}" }>;
	using Exception_FileOpenFailure = ExceptionTemplate<std::string, {"FILE_OPEN_FAILURE" }, { "{}: {}" }>;

	class FD final
	{
	public:
		enum class E_Mode : uint8
		{
			CREATE_ON_ACCESS,
			APPEND
		};
	private:
		using H = psize;
		static constexpr H		INVALID_H = 0;
		H						handle = INVALID_H;
		std::bitset<8>			mode_mask = 0;
		std::filesystem::path	path;
	public:
		explicit FD(std::filesystem::path path, const std::flat_set<E_Mode>& mode_mask = {});
		FD() = default;
		FD(const FD&) = delete;
		FD(FD&&) noexcept;
		FD& operator=(const FD&) = delete;
		FD& operator=(FD&&) noexcept;
		~FD();

		[[nodiscard]] std::expected<void, Exception_FileOpenFailure> open(const std::filesystem::path& path, const std::flat_set<E_Mode>& mode_mask = {});
		[[nodiscard]] std::expected<void, Exception_FileEOF> read(std::span<uint8> external_buffer) const;
		[[nodiscard]] std::expected<void, Exception_FileWriteFailure> write(const std::span<const uint8> external_buffer) const;
		void close() const;
	};
}