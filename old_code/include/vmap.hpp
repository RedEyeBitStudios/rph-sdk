#pragma once
//
// Created by cppearl on 30.11.2026.
//
#include "fundamentals.hpp"

namespace rdn::vmap
{
	class MapFile final
	{
	private:
		void* handle = nullptr;
	public:
		// TODO: Make interface and implement it.
		~MapFile() = delete;
	};

	class MapAnonymous final
	{
	private:
		void* handle = nullptr;
	public:
		// TODO: Make interface and implement it.
		~MapAnonymous() = delete;
	};
}