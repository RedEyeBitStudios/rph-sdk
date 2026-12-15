//
// Created by cppearl on 23.11.2026.
//
#ifdef __gnu_linux__
#include <rdn/file_descriptor.hpp>
#include <filesystem>
#include <cassert>
#include <unistd.h>
#include <fcntl.h>

using rdn::fd::FileDescriptor;

static constexpr int STANDARD_OPEN_FLAGS = O_LARGEFILE;

template<typename ERR_T>
static void throwError(std::string_view path)
{
	throw ERR_T(std::format("{}: {}", path, ERR_T::locale()));
}

void FileDescriptor::open(const std::string_view path, const ModeIO mode)
{
#ifndef _NDEBUG
	if (mode.checkFlag(E_ModeIO::CREATE_AT_ACCESS))
	{
		assert(mode.checkFlag(E_ModeIO::WRITE_ONLY));
		assert(!std::filesystem::exists(path.data()));
	}
#endif

	const int open_flags = STANDARD_OPEN_FLAGS |
		(mode.checkFlag(E_ModeIO::WRITE_ONLY) ? O_WRONLY | O_APPEND : O_RDONLY) |
		(mode.checkFlag(E_ModeIO::CREATE_AT_ACCESS) ? O_CREAT | O_TRUNC : 0);

	const auto result = ::open(path.data(), open_flags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
	assert(result != -1);;
	if (result == -1)
	{
		if (mode.checkFlag(E_ModeIO::CREATE_AT_ACCESS))
		{
			throwError<errlib::Exception_FileCreationFailure>(path);
		}
		else
		{
			throwError<errlib::Exception_FileOpenFailure>(path);
		}
	}

	this->native_handle = static_cast<NativeFD>(result);
}

void FileDescriptor::close() const
{
	assert(this->native_handle != INVALID_FD);
	::close(static_cast<int>(this->native_handle));
}

std::expected<void, rdn::errlib::Exception_NoAvailableMemory> FileDescriptor::write(const std::span<uint8> buffer) const
{
	assert(!buffer.empty());
	assert(this->native_handle != INVALID_FD);
	if (const auto result = ::write(static_cast<int>(this->native_handle), buffer.data(), buffer.size()); result < buffer.size_bytes())
	{
		using Err = ::rdn::errlib::Exception_NoAvailableMemory;
		return std::unexpected(Err(Err::locale()));
	}
	return {};
}

std::vector<uint8> FileDescriptor::read(const psize bytes_count) const
{
	assert(this->native_handle != INVALID_FD);
	std::vector<uint8> tmp(bytes_count);
	const auto read_bytes_count = ::read(static_cast<int>(this->native_handle), tmp.data(), bytes_count);
	const auto view = std::span(tmp.data(), read_bytes_count);
	return { view.begin(), view.end() };
}
#endif
