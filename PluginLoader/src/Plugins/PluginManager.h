#pragma once
#include <vector>
#include "LoadedPlugin.h"

namespace VitoHook::PluginLoader::Plugins
{
	class PluginManager
	{
	private:
		std::vector<LoadedPlugin> plugins{};

	public:
		inline explicit PluginManager() noexcept {}

		inline std::vector<LoadedPlugin>& GetPlugins() noexcept { return plugins; }

		void LoadAll() noexcept;
		void Terminate(LoadedPlugin& p) noexcept;
		void TerminateAll() noexcept;
	};
}
