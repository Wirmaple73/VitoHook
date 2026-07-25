#pragma once
#include <string>
#include "framework.h"
#include "VitoSDK/include/IPlugin.h"

namespace VitoHook::PluginLoader::Plugins
{
	struct LoadedPlugin
	{
		const HMODULE Handle = nullptr;
		VitoSDK::IPlugin* Instance = nullptr;

		const std::string Name;

		inline explicit LoadedPlugin(HMODULE handle, VitoSDK::IPlugin* instance, std::string_view name)
			: Handle{ handle }, Instance{ instance }, Name{ name } {}

		inline VitoSDK::IPlugin* operator ->() const noexcept { return Instance; }
		inline VitoSDK::IPlugin& operator *() const noexcept { return *Instance; }
	};
}
