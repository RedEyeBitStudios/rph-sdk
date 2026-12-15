//
// Created by cppearl on 25.11.2026.
//
#include <rdn/file_descriptor.hpp>
#include <filesystem>
#include <cassert>

int main()
{
	assert(std::filesystem::exists(TEST_FILE_NAME));

	const rdn::fd::FileDescriptor file(TEST_FILE_NAME, { rdn::fd::E_ModeIO::WRITE_ONLY });
	std::vector<uint8> data_set{ 242, 211, 88, 33 };
	return !(file.write(data_set).has_value() && std::filesystem::file_size(TEST_FILE_NAME) == std::span(data_set).size_bytes());
}