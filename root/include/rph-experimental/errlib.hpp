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
		std::string					message;
		const std::string_view		code;

	public:
		Exception() = delete;

		Exception(std::string_view id, const IF_Exception& info) : code(id)
		{
			// TODO: Use something that allows to query localized message: PR-15122026/2
			const std::string localized_msg = "";
			const std::string target_msg = std::format
			(
				"{} {} {}",
				info.pre_msg,
				localized_msg,
				info.post_msg
			);
			this->message = target_msg;
		}
		~Exception() override = default;

		[[nodiscard]] const char* what() const noexcept override;
		[[nodiscard]] std::string_view id() const noexcept;
	};
}