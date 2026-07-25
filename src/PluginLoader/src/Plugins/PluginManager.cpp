#include <filesystem>
#include "PluginManager.h"
#include "../Logging/Logger.h"
#include "LoadedPlugin.h"
#include "VitoSDK/include/IPlugin.h"

namespace fs = std::filesystem;

using namespace VitoHook;
using namespace PluginLoader::Logging;

using PluginLoader::Plugins::PluginManager;

void PluginManager::LoadAll() noexcept
{
    const fs::path pluginDir = fs::current_path() / L"Plugins";
    VH_LOG("Looking for plugins in '" + pluginDir.string() + "'...");

    if (!fs::exists(pluginDir))
    {
        VH_LOG("The folder '" + pluginDir.string() + "' does not exist. No plugins were loaded.");
        return;
    }

    int numPluginsLoaded = 0;

    for (const auto& entry : fs::directory_iterator(pluginDir))
    {
        const std::string pluginName = entry.path().filename().string();

        if (entry.path().extension() != ".vhp")
        {
            VH_LOG(std::format("Skipping {} as the file extension is not 'vhp'.", pluginName));
            continue;
        }

        const HMODULE handle = LoadLibraryW(entry.path().c_str());

        if (!handle)
        {
            VH_LOG(std::format("The plugin {} could not be loaded: LoadLibraryW returned an invalid handle.", pluginName), LogSeverity::Warning);
            continue;
        }

        const auto createFn = reinterpret_cast<VitoSDK::IPlugin* (*)()>(GetProcAddress(handle, "CreatePlugin"));

        if (!createFn)
        {
            FreeLibrary(handle);

            VH_LOG(std::format("The plugin {} could not be loaded: The function 'CreatePlugin' could not be located inside the plugin.", pluginName), LogSeverity::Warning);
            continue;
        }

        const auto instance = createFn();

        if (!instance)
        {
            FreeLibrary(handle);

            VH_LOG(std::format("The plugin {} could not be loaded: The plugin instance could not be created.", pluginName), LogSeverity::Warning);
            continue;
        }

        instance->OnLoad();
        plugins.emplace_back(handle, instance, entry.path().stem().string());

        VH_LOG(std::format("The plugin '{}' has been loaded.", pluginName));
        numPluginsLoaded++;
    }

    if (numPluginsLoaded > 0)
        VH_LOG(std::to_string(numPluginsLoaded) + " plugins have been loaded.");
    else
        VH_LOG("No plugins have been loaded. Either an error has occurred or no plugins exist in '" + pluginDir.string() + "'.");
}

void PluginManager::Terminate(LoadedPlugin& p) noexcept
{
    p->OnTerminate();
    //plugins.erase();

    VH_LOG(std::format("The script {} has been terminated.", p.Name));
}

void PluginManager::TerminateAll() noexcept
{
	for (LoadedPlugin& p : plugins)
        Terminate(p);

    VH_LOG("All plugins have been terminated.");
}
