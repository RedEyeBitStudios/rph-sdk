//
// Created by cppearl on 16.12.2026.
//
#include <rph-experimental/errlib.hpp>
#include <rph-experimental/system_locale.hpp>
#include <format>
#include <cassert>
#include <tinyxml2.h>

using rph::Exception;

Exception::Exception(std::string_view id, const IF_Exception& info) : code(id)
{
	const auto path = std::format("{}/locales/errlib.xml", rph::env::RPH_SDK_PATH.value_or(""));
	tinyxml2::XMLDocument doc;

	// All validation of locale XML will be done by external tool. This is why there is no option to occur invalid XML document load.
	try
	{
		if (doc.LoadFile(path.c_str()) == tinyxml2::XML_SUCCESS)
		{
			assert(doc.RootElement() != nullptr);

			const auto lang = rph::LanguageLocale::detect();
			const auto entry = doc.RootElement()->FirstChildElement(this->id().data());
			assert(entry != nullptr);


			auto localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(lang).c_str());
			if (localized_msg_entry == nullptr)
			{
				// Every XML MUST have at least EN translation. If no, developers must add it. Also external tool validates it.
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
	catch (const std::exception&) {}
}
const char* Exception::what() const noexcept
{
	return this->message.c_str();
}
