//
// Created by cppearl on 24.12.2026.
//
#ifdef __gnu_linux__
#include <rph-experimental/fd.hpp>
#include <unistd.h>
#include <fcntl.h>
#include <cassert>

using rph::FD;

std::expected<void, rph::Exception_FileOpenFailure> FD::open(const std::filesystem::path& path, const std::flat_set<E_Mode>& mode_mask)
{
	assert(this->handle == INVALID_H);

	int open_flags = 0;
	if (mode_mask.empty())
	{
		open_flags = O_RDONLY;
	}
	else
	{
		open_flags = O_WRONLY;

		if (mode_mask.contains(E_Mode::CREATE_ON_ACCESS))
		{
			open_flags |= O_CREAT | O_TRUNC;
		}
		if (mode_mask.contains(E_Mode::APPEND))
		{
			open_flags |= O_APPEND;
		}
	}

	const auto open_result = ::open(path.c_str(), open_flags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH);
	if (open_result == -1)
	{
		return std::unexpected<Exception_FileOpenFailure>(path.generic_string());
	}
	this->handle = static_cast<H>(open_result);
	for (auto& bit : mode_mask)
	{
		this->mode_mask.set(static_cast<psize>(bit));
	}
	return {};
}

std::expected<void, rph::Exception_FileEOF> FD::read(std::span<uint8> external_buffer) const
{
	assert(this->mode_mask.none());
	assert(this->handle != INVALID_H);
	assert(external_buffer.size_bytes() > 0);

	const auto read_bytes_count = ::read(static_cast<int>(this->handle), external_buffer.data(), external_buffer.size_bytes());
	if (read_bytes_count == 0)
	{
		return std::unexpected<Exception_FileEOF>(this->path.generic_string());
	}
	return {};
}

std::expected<void, rph::Exception_FileWriteFailure> FD::write(const std::span<const uint8> external_buffer) const
{
	assert(this->mode_mask.any());
	assert(this->handle != INVALID_H);
	assert(external_buffer.size_bytes() > 0);

	if (const auto result = ::write(static_cast<int>(this->handle), external_buffer.data(), external_buffer.size_bytes()); result == -1)
	{
		return std::unexpected<rph::Exception_FileWriteFailure>(this->path.generic_string());
	}
	return {};
}

void FD::close() const
{
	assert(this->handle != INVALID_H);
	::close(static_cast<int>(this->handle));
}

#endif
