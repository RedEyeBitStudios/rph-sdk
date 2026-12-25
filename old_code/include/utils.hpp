#pragma once
#include <string_view>
#include <flat_map>
#include <vector>
#include "fundamentals.hpp"
#include <bitset>
#include <inplace_vector>
//
// Created by workstation on 4.09.2026.
//

namespace rdn
{
	class DynamicLibrary final
	{
	private:
		void* handle = nullptr;
		[[nodiscard]] void* getSymbolIntern(std::string_view name) const;
	public:
		DynamicLibrary() = default;
		DynamicLibrary(const DynamicLibrary&) = delete;
		DynamicLibrary(DynamicLibrary&& p) noexcept;
		explicit DynamicLibrary(std::string_view path);

		void open(std::string_view path);
		void close();

		DynamicLibrary& operator=(const DynamicLibrary&) = delete;
		DynamicLibrary& operator=(DynamicLibrary&& p) noexcept;
		~DynamicLibrary();

		template<typename T>
		T* getSymbol(std::string_view name) const
		{
			return reinterpret_cast<T*>(this->getSymbolIntern(name));
		}
	};
}