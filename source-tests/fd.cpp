//
// Created by cppearl on 25.12.2026.
//
#include <rph-experimental/fd.hpp>
#include <filesystem>
#include <array>
#include <cassert>

int main()
{
	constexpr std::array<uint8, 4> data{ 43, 21, 23, 65 };
	bool test0 = false;
	if (const auto result = rph::FD(TEST_FILE_NAME, { rph::FD::E_Mode::CREATE_ON_ACCESS, rph::FD::E_Mode::APPEND }).write(std::span(data.begin(), data.end())); result.has_value())
	{
		test0 = std::filesystem::exists(TEST_FILE_NAME) && std::filesystem::file_size(TEST_FILE_NAME) == data.size();
		assert(test0);
	}
	std::array<uint8, 4> read_buffer{};
	bool test1 = false;
	if (const auto result = rph::FD(TEST_FILE_NAME).read(read_buffer); result.has_value())
	{
		test1 = read_buffer == data;
		assert(test1);
	}

	return !(test0 && test1);
}