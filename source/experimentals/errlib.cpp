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
	// TODO: Use something that allows to query localized message: PR-15122026/2
	const auto lang = rph::LanguageLocale::detect();
	const std::string $RPH_SDK_PATH = std::getenv("RPH_SDK_PATH") == nullptr ? "" : std::getenv("RPH_SDK_PATH");
	const std::string path = std::format("{}/locales/errlib.xml", $RPH_SDK_PATH);

	if (std::filesystem::exists(path.data()))
	{
		tinyxml2::XMLDocument doc;
		doc.LoadFile(path.data());

		auto entry = doc.RootElement()->FirstChildElement(this->id().data());

		auto localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(lang).c_str());
		if (localized_msg_entry == nullptr)
		{
			localized_msg_entry = entry->FirstChildElement(static_cast<std::string>(rph::E_LanguageLocales::EN).c_str());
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
	else
	{
		this->message = "Invalid message";
	}
}

std::string_view Exception::id() const noexcept
{
	return this->code;
}

const char* Exception::what() const noexcept
{
	return this->message.c_str();
}
