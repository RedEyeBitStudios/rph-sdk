//
// Created by cppearl on 23.11.2026.
//
#include <utility>
#include <rdn/file_descriptor.hpp>

using rdn::fd::ModeIO;

ModeIO::ModeIO(std::initializer_list<E_ModeIO> modes)
{
	std::flat_set<E_ModeIO> tmp_uniques{modes.begin(), modes.end()};
	for (const auto flag : modes)
	{
		this->mode_mask.set(std::to_underlying(flag), true);
	}
}
ModeIO::ModeIO(const std::flat_set<E_ModeIO>& modes)
{
	for (const auto flag : modes)
	{
		this->mode_mask.set(std::to_underlying(flag), true);
	}
}
uint8 ModeIO::mask() const
{
	return static_cast<uint8>(this->mode_mask.to_ulong());
}
bool ModeIO::checkFlag(const E_ModeIO flag) const
{
	return this->mode_mask.test(std::to_underlying(flag));
}
