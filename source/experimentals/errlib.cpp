//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/errlib.hpp>
#include <rph-experimental/system_locale.hpp>
#include <filesystem>
#include <format>
#include <cassert>
#include <tinyxml2.h>

using rph::Exception;

Exception::Exception(std::string_view id, const IF_Exception& info) : code(id)
{
	this->message = "<null-msg>";
	const auto path = std::format("{}/locales/errlib.xml", rph::env::RPH_SDK_PATH.value_or(""));
	tinyxml2::XMLDocument doc;

	// All validation of locale XML will be done by external tool. There is no option to return null pointer in any case by XMLDocument.
	try
	{
		if (doc.LoadFile(path.c_str()) == tinyxml2::XML_SUCCESS)
		{
			// Every XML must have <root> of tree.
			assert(doc.RootElement() != nullptr);

			const auto lang = rph::LanguageLocale::detect();
			const auto entry = doc.RootElement()->FirstChildElement(this->id().data());

			// Locale XML MUST contain id of exception.
			assert(entry != nullptr);


			auto localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(lang).c_str());
			if (localized_msg_entry == nullptr)
			{
				// Every XML MUST have at least EN translation. If no, developers must
				localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(rph::E_LanguageLocales::EN).c_str());
				assert(localized_msg_entry != nullptr);
			}

			assert(localized_msg_entry->GetText() != nullptr);
			this->message = std::format
			(
				"{}{}{}",
				info.pre_msg,
				localized_msg_entry->GetText(),
				info.post_msg
			);
		}
	}
	catch (const std::exception&)
	{
		this->message = "<null-msg>";
		return;
	}

}
constexpr std::string_view Exception::id() const noexcept
{
	return this->code;
}
const char* Exception::what() const noexcept
{
	return this->message.c_str();
}
