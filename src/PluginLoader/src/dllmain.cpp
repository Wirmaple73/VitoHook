#include "framework.h"
#include "GlobalIncludes/Utils/Win32.h"
#include "Plugins/PluginManager.h"
#include "Logging/Logger.h"
#include "VitoSDK/include/Mafia/GUI/CGameGuiModule.h"

using namespace VitoHook;
using namespace PluginLoader::Plugins;
using namespace PluginLoader::Logging;

static HMODULE moduleHandle;
static PluginManager manager{};

static DWORD WINAPI MainThread(LPVOID lpThreadParameter) noexcept
{
    VH_LOG("VitoHook Plugin Loader 1.0.0 loaded.");
    manager.LoadAll();

    while (true)
    {
        //if (terminationRequested)
        //    break;

        float dtSeconds = 1.0f / 65.0f;  // Retrieve from the game later

        for (auto& plugin : manager.GetPlugins())
        {
            if (plugin->ShouldTerminate())
            {
                manager.Terminate(plugin);
                continue;
            }

            if (VitoSDK::Mafia::GUI::CGameGuiModule::instance->isPaused)
                break;
            
            plugin->Update(dtSeconds);
        }

        Sleep(static_cast<int>(dtSeconds * 1000.0f));  // TODO: Remove after hooking into the game loop
    }

    manager.TerminateAll();

    FreeLibraryAndExitThread(moduleHandle, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) noexcept
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        moduleHandle = hModule;

        CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
    }

    return true;
}

