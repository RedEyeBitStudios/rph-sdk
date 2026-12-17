#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <rph/rph.hpp>
#include <exception>

namespace rph
{
	struct IF_Exception final
	{
		std::string		pre_msg = "";
		std::string		post_msg = "";
	};

	class Exception : public std::exception
	{
	private:
		std::string					message = "<null-msg>";
		const std::string_view		code;

	public:
		Exception() = delete;

		Exception(std::string_view id, const IF_Exception& info);
		~Exception() override = default;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] constexpr std::string_view id() const noexcept
		{
			return this->code;
		}
	};

	template<std::array<char, 50> EXCEPTION_ID>
	class ExceptionTemplate : public Exception
	{
	public:
		ExceptionTemplate(IF_Exception info) : Exception(std::string_view(EXCEPTION_ID.begin(), EXCEPTION_ID.end()), std::move(info)) {}
		~ExceptionTemplate() override = default;
	};

	using Exception_MissingFile = ExceptionTemplate<{"MISSING_FILE"}>;
}