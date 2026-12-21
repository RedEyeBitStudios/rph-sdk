//
// Created by cppearl on 21.12.2026.
//
#include <rph-experimental/exception.hpp>

using rph::Exception_MissingFile;

template <>
std::string Exception_MissingFile::constructMessage(std::string_view msg) const noexcept
{
	return std::format(Exception_MissingFile::FMT, msg, this->error_details);
}