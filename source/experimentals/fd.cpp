//
// Created by cppearl on 23.12.2026.
//
#include <rph-experimental/fd.hpp>

using rph::FD;

FD::FD(FD&& rv) noexcept
{
	this->handle = rv.handle;
	this->mode_mask = rv.mode_mask;
	this->path = std::move(rv.path);
	rv.handle = 0;
}

FD::FD(std::filesystem::path path, const std::flat_set<E_Mode>& mode_mask)
{
	if (auto result = this->open(path, mode_mask); !result.has_value())
	{
		throw std::move(result.error());
	}
}

FD& FD::operator=(FD&& rv) noexcept
{
	if (this->handle != 0)
	{
		this->close();
	}
	this->handle = rv.handle;
	this->mode_mask = rv.mode_mask;
	this->path = std::move(rv.path);
	rv.handle = 0;

	return *this;
}

FD::~FD()
{
	if (this->handle != 0)
	{
		this->close();
	}
}
