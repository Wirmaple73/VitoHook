#include "framework.h"
#include "VitoSDK/include/IPlugin.h"
#include "RainbowRide.h"

using namespace VitoHook;

using SamplePlugins::RainbowRide;
using VitoSDK::IPlugin;

extern "C"
{
    inline __declspec(dllexport) IPlugin* CreatePlugin() noexcept { return new RainbowRide{}; }

    inline __declspec(dllexport) void DestroyPlugin(IPlugin* plugin) noexcept { delete plugin; }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    return true;
}
