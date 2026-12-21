//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/exception.hpp>
#include <rph-experimental/system_locale.hpp>
#include <format>
#include <tinyxml2.h>

using rph::Exception;

Exception::Exception(std::string_view id, const IF_Exception& info) : code(id)
{
	// All validation of locale XML will be done by external tool. This is why there is no option to occur invalid XML document load.
	try
	{
		const auto environment = rph::env("RPH_SDK_PATH");
		if (!environment.has_value() || environment->empty())
		{
			return;
		}
		const auto path = std::format("{}/locales/errlib.xml", environment.value());
		tinyxml2::XMLDocument doc;

		if (doc.LoadFile(path.c_str()) == tinyxml2::XML_SUCCESS)
		{
			if (doc.RootElement() == nullptr)
			{
				return;
			}
			const auto entry = doc.RootElement()->FirstChildElement(std::string(this->id()).c_str());
			if (entry == nullptr)
			{
				return;
			}

			const auto lang = rph::LanguageLocale::detect();
			auto localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(lang).c_str());
			if (localized_msg_entry == nullptr || localized_msg_entry->GetText() == nullptr)
			{
				// Every XML MUST have at least EN translation. If no, developers must add it. Also external tool validates it.
				localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(rph::E_LanguageLocales::EN).c_str());
			}

			if (localized_msg_entry == nullptr || localized_msg_entry->GetText() == nullptr)
			{
				return;
			}
			this->message = std::make_shared<std::string>
			(
				std::format
				(
					"{}{}{}",
					info.pre_msg,
					localized_msg_entry->GetText(),
					info.post_msg
				)
			);
		}
	}
	catch (const std::exception&) {}
}
const char* Exception::what() const noexcept
{
	return this->message == nullptr ? "<invalid-msg>" : this->message->c_str();
}
