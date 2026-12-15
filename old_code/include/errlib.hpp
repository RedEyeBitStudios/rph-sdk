#pragma once
//
// Created by cppearl on 16.11.2026.
//
#include "../rph/intern/fundamentals.hpp"
#include <concepts>
#include <utility>
#include <exception>
#include <string_view>

namespace rph::intern
{
	template<typename T>
	concept C_ErrorCodeEnumT = std::is_scoped_enum_v<T> && std::is_same_v<std::underlying_type_t<T>, uint32>;

	template<typename T>
	concept C_ErrorCodeType =  C_ErrorCodeEnumT<T> || std::is_same_v<uint32, T>;

	class ExceptionBase : public std::exception
	{
	private:
		const uint32		code;
		std::string			message;
	protected:
		[[nodiscard]] static std::string getLocaleByCode(uint32 err_code);
	public:
		ExceptionBase() = delete;
		explicit ExceptionBase(std::string_view msg, std::string_view );
		~ExceptionBase() override = default;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] uint32 getCode() const noexcept;
	};
}
#define RPH_MAKE_EXCEPTION(title) static constexpr std::string_view title = #title;
namespace rph
{
	struct E_ExceptionID
	{
		RPH_MAKE_EXCEPTION(FILE_CREATION_FAILURE);
		RPH_MAKE_EXCEPTION(FILE_OPEN_FAILURE);
		RPH_MAKE_EXCEPTION(FILE_INVALID_DESCRIPTOR);
		RPH_MAKE_EXCEPTION(NO_AVAILABLE_MEMORY);
	};

	class Exception : public std::exception
	{
	private:
		const std::string_view	error_code;
		std::string				msg;
	public:
		Exception() = delete;
		explicit Exception(std::string_view error_code, std::string_view message);
		~Exception() override = default;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] std::string_view getCode() const noexcept;
	};
}
