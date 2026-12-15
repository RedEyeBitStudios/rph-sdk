//
// Created by cppearl on 25.11.2026.
//
#include <rdn/file_descriptor.hpp>
#include <filesystem>

int main()
{
	rdn::fd::FileDescriptor fd(TEST_FILE_NAME, { rdn::fd::E_ModeIO::CREATE_AT_ACCESS, rdn::fd::E_ModeIO::WRITE_ONLY });
	return !(std::filesystem::exists(TEST_FILE_NAME));
}