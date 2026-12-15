//
// Created by cppearl on 16.11.2026.
//
#include <rdn/errlib.hpp>
#include <cstdlib>
#include <tinyxml2.h>
#include <cassert>
#include <filesystem>
#include <format>
#include <rdn/locale.hpp>

using rdn::errlib::intern::ExceptionBase;

ExceptionBase::ExceptionBase(const std::string_view msg, const uint32 err_code) : code(err_code)
{
	this->message = msg.data();
}
const char* ExceptionBase::what() const noexcept
{
	return this->message.c_str();
}
uint32 ExceptionBase::getCode() const noexcept
{
	return this->code;
}
std::string ExceptionBase::getLocaleByCode(const uint32 code)
{
	const auto locale = rdn::locale::SystemLocale().get();

	tinyxml2::XMLDocument document;
	const auto env_var = std::getenv("RPH_SDK_PATH");
	const auto path = std::format("{}/locales/errlib.xml", env_var);
	assert(std::filesystem::exists(path.data()));
	document.LoadFile(path.data());

	auto entry = document.RootElement()->FirstChildElement();
	while (entry != nullptr)
	{
		const auto id = entry->UnsignedAttribute("id");
		assert(id > 0);
		if (id == code)
		{
			if (auto msg_ptr = entry->FirstChildElement(std::string(locale.begin(), locale.end()).data()); msg_ptr != nullptr)
			{
				return msg_ptr->GetText();
			}
			else
			{
				return entry->FirstChildElement(std::string("en").data())->GetText();
			}
		}
		entry = entry->NextSiblingElement();
	}

	assert(false);
	return "!!LOCALE NOT FOUND!!";
}
