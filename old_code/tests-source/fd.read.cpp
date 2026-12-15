//
// Created by cppearl on 25.11.2026.
//
#include <rdn/file_descriptor.hpp>
#include <filesystem>

int main()
{
	const std::vector<uint8> data_set{ 242, 211, 88, 33 };
	const rdn::fd::FileDescriptor file(TEST_FILE_NAME);
	const auto read_result = file.read(std::filesystem::file_size(TEST_FILE_NAME));
	std::filesystem::remove(TEST_FILE_NAME);
	return !(read_result == data_set);
}