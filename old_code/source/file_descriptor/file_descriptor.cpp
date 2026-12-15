//
// Created by cppearl on 18.11.2026.
//
#include <rdn/file_descriptor.hpp>

using rdn::fd::FileDescriptor;

FileDescriptor::FileDescriptor(std::string_view path, ModeIO mode)
{
	this->mode_io = mode;
	this->open(path, mode);
}

FileDescriptor::FileDescriptor(FileDescriptor&& rv) noexcept
{
	this->native_handle = rv.native_handle;
	this->mode_io = rv.mode_io;
	rv.native_handle = INVALID_FD;
}

FileDescriptor& FileDescriptor::operator=(FileDescriptor&& rv) noexcept
{
	if (this->native_handle != INVALID_FD)
	{
		this->close();
		this->native_handle = INVALID_FD;
	}
	this->native_handle = rv.native_handle;
	this->mode_io = rv.mode_io;
	rv.native_handle = INVALID_FD;
	return *this;
}

FileDescriptor::~FileDescriptor()
{
	if (this->native_handle != INVALID_FD)
	{
		this->close();
	}
	this->native_handle = INVALID_FD;
}

rdn::fd::ModeIO FileDescriptor::mode() const
{
	return this->mode_io;
}