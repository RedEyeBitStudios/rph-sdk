#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <exception>
#include <rph/intern/fixed_string.hpp>
#include <string_view>
#include <string>
#include <stacktrace>
#include <format>
#include <memory>
#include <cassert>

namespace rph
{
	class Exception : public std::exception
	{
	protected:
		std::shared_ptr<std::stacktrace> stacktrace = nullptr;

		Exception() : std::exception()
		{
			this->stacktrace = std::make_shared<std::stacktrace>(std::stacktrace::current());
		}
	public:
		[[nodiscard]] virtual std::string_view id() const noexcept = 0;
		[[nodiscard]] const char* what() const noexcept override
		{
			// Use constructMessage instead.
			assert(false);
			return "";
		}
		virtual void constructMessage(std::string_view msg, std::span<char> output_buffer) const = 0;
		[[nodiscard]] std::stacktrace& getStackTrace() const noexcept
		{
			return *this->stacktrace.get();
		}
	};

	template<typename T, FixedString EXCEPTION_ID, FixedString FMT_PARAM> requires (!std::is_void_v<T>)
	class ExceptionTemplate final : public Exception
	{
	private:
		T									error_details;
		constexpr static const char* FMT =	FMT_PARAM.data;
	public:
		explicit ExceptionTemplate(T data) : error_details(std::move(data)) {}
		[[nodiscard]] std::string_view id() const noexcept override
		{
			return static_cast<std::string_view>(EXCEPTION_ID);
		}
		void constructMessage(std::string_view msg, std::span<char> output_buffer) const override;
	};

	using Exception_MissingFile = ExceptionTemplate<std::string, { "MISSING_FILE" }, { "{}: {}" }>;
}