#pragma once
//
// Created by cppearl on 16.12.2026.
//
#include <rph/rph.hpp>
#include <exception>

#define RPH_MAKE_EXCEPTION_T(ExceptionID, ExceptionClassName) class ExceptionTemplate : public Exception { public: Exception }

namespace rph
{
	struct IF_Exception final
	{
		std::string		pre_msg = "";
		std::string		post_msg = "";
	};
	using ExceptionID = std::array<char, 50>;

	class Exception : public std::exception
	{
	private:
		std::string				message = "<null-msg>";
		const ExceptionID		code;

	public:
		Exception() = delete;

		Exception(ExceptionID id, const IF_Exception& info);
		~Exception() override = default;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] constexpr ExceptionID id() const noexcept
		{
			return this->code;
		}
	};

	template<ExceptionID EXCEPTION_ID>
	class ExceptionTemplate : public Exception
	{
	public:
		ExceptionTemplate(IF_Exception info) : Exception(EXCEPTION_ID, std::move(info)) {}
		~ExceptionTemplate() override = default;
	};

	using Exception_MissingFile = ExceptionTemplate<{"MISSING_FILE"}>;
}