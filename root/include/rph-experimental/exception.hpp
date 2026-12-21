#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <exception>
#include <rph/intern/fixed_string.hpp>
#include <string_view>
#include <string>
#include <stacktrace>
#include <memory>

namespace rph
{
	class Exception : public std::exception
	{
	protected:
		std::shared_ptr<std::stacktrace> stacktrace = nullptr;
		Exception(const bool capture_stack = true) : std::exception()
		{
			if (capture_stack)
			{
				this->stacktrace = std::make_shared<std::stacktrace>(std::stacktrace::current());
			}
		}
	public:
		[[nodiscard]] virtual std::string_view id() const noexcept = 0;
		[[nodiscard]] virtual std::string constructMessage(std::string_view msg) const noexcept = 0;
		[[nodiscard]] std::string getStackTrace() const noexcept
		{
			if (this->stacktrace != nullptr)
			{
				return std::format("{}", *this->stacktrace.get());
			}
			return {};
		}
	};

	template<typename T, FixedString EXCEPTION_ID, FixedString FMT_PARAM>
	class ExceptionTemplate final : public Exception
	{
	private:
		T									error_details;
		static constexpr std::string_view	FMT = FMT_PARAM.data;
	public:
		explicit ExceptionTemplate(const T& data, bool collect_stacktrace) : Exception(collect_stacktrace), error_details(data) {}
		[[nodiscard]] std::string_view id() const noexcept override
		{
			return EXCEPTION_ID.data;
		}
		[[nodiscard]] std::string constructMessage(std::string_view msg) const noexcept override;
	};

	using Exception_MissingFile = ExceptionTemplate<std::string, { "MISSING_FILE" }, { "{}: {}" }>;
}