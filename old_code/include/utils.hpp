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

	enum class E_ModeIO : uint8
	{
		WRITE,
		READ,
		APPEND,
		TRUNC
	};

	using ModeIO = std::inplace_vector<E_ModeIO, 4>;

	class FileView final
	{
	private:
		void* handle = nullptr;
		std::bitset<8> mode;
	public:
		FileView() = default;
		explicit FileView(std::string_view path);

		FileView(const FileView&) = delete;
		FileView(FileView&& p) noexcept;
		~FileView();

		void open(std::string_view path);
		void close();
		[[nodiscard]] std::span<char> view() const;
		void update() const;
	};



	class FileMap final
	{
	private:
		void* handle = nullptr;
		std::bitset<8> mode;
	public:
		FileMap() = default;
		explicit FileMap(std::string_view path);
		FileMap(const FileMap&) = delete;
		FileMap(FileMap&& p) noexcept;
		~FileMap();
		void open(std::string_view path);
		void close();
		[[nodiscard]] const std::span<uint8> safeView() const;
		[[nodiscard]] uint8* view();
		[[nodiscard]] const uint8* view() const;
	};

	class ConfigINI final
	{
	private:
		std::string file_name;
		std::flat_map<std::string, std::string> ini;

	public:
		ConfigINI() = default;
		explicit ConfigINI(std::string_view path);
		~ConfigINI() = default;
		ConfigINI(const ConfigINI&) = delete;
		ConfigINI(ConfigINI&& p) noexcept;
		ConfigINI& operator=(const ConfigINI&) = delete;
		ConfigINI& operator=(ConfigINI&& p) noexcept;

		void import(std::string_view path);
		void update();

		[[nodiscard]] std::flat_map<std::string, std::string>& content();
		[[nodiscard]] const std::flat_map<std::string, std::string>& content() const;
	};

	class Locale final
	{
	private:
		std::flat_map<uint32, std::string> locales;

	public:
		Locale() = default;
		Locale(const Locale&) = delete;
		Locale(Locale&& p) noexcept;
		Locale& operator=(const Locale&) = delete;
		Locale& operator=(Locale&& p) noexcept;
		~Locale() = default;

		explicit Locale(std::string_view name);

		void import(std::string_view name);
		std::optional<std::string_view> operator[](uint64 id) const;
		const decltype(Locale::locales)& view() const;
	};

	class ArchiveZip final
	{
	private:
		void* handle = nullptr;
	public:
		ArchiveZip() = default;
		~ArchiveZip() = default;
		void open(std::string_view path);
		
	};
}