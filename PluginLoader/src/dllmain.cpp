#include "pch.h"

static HMODULE moduleHandle;

static DWORD WINAPI MainThread(LPVOID lpThreadParameter) noexcept
{
    // Load DLLs here

    FreeLibraryAndExitThread(moduleHandle, 0);
    return 0;
}

static BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) noexcept
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        moduleHandle = hModule;

        CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
    }

    return true;
}

