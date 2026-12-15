#pragma once
//
// Created by workstation on 7.09.2026.
//

#include "fundamentals.hpp"
#include "utils.hpp"


namespace rdn
{
	struct IF_MetaInfo final
	{
		std::string_view app_name;
		struct
		{
			uint16 major;
			uint16 minor;
			uint16 hotfix;
		} version;
	};

	class I_Globals final
	{
	public:
		[[nodiscard]] static IF_MetaInfo engineMetaInfo();
		[[nodiscard]] static IF_MetaInfo appMetaInfo();
		static void requestQuit();
		[[nodiscard]] static std::string_view localeUserPreferred();
		[[nodiscard]] static std::vector<std::string_view> localeInstalled();
		static void localeSet(std::string_view locale);
		[[nodiscard]] static std::string_view localeQuery(uint64 locale_id);
	};
}