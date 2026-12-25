//
// Created by cppearl on 21.12.2026.
//
#include <rph-experimental/fd.hpp>

#include "../../root/include/rph-experimental/fd.hpp"

using rph::Exception_FileEOF;

template <>
void Exception_FileEOF::constructMessage(std::string_view msg, std::span<char> output_buffer) const
{
	if (!output_buffer.empty())
	{
		std::format_to_n(output_buffer.begin(), static_cast<int64>(output_buffer.size() - 1), FMT, msg, this->error_details);
		output_buffer.back() = '\0';
	}
}