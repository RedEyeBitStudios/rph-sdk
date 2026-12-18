#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <exception>
#include <rph/intern/fixed_string.hpp>
#include <string_view>
#include <string>
#include <memory>

namespace rph
{
	struct IF_Exception final
	{
		std::string		pre_msg;
		std::string		post_msg;
	};

	class Exception : public std::exception
	{
	private:
		std::shared_ptr<const std::string>	message;
		std::string_view					code;
	protected:
		Exception(std::string_view id, const IF_Exception& info);
	public:
		Exception() = delete;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] std::string_view id() const noexcept
		{
			return this->code;
		}
	};

	template<FixedString EXCEPTION_ID>
	class ExceptionTemplate : public Exception
	{
	public:
		explicit ExceptionTemplate(const IF_Exception& info) : Exception(static_cast<std::string_view>(EXCEPTION_ID), info) {}
	};

	using Exception_MissingFile = ExceptionTemplate<{ "MISSING_FILE" }>;
}