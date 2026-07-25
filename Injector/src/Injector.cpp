#include <iostream>
#include "GlobalIncludes/Utils/Win32.h"
#include "GlobalIncludes/Exceptions.h"

using namespace VitoHook::Exceptions;
using VitoHook::Utils::Win32;

static inline int PauseAndGetExitCode(const bool success = true) noexcept
{
    std::cout << "\nPress ENTER to exit...";
    std::cin.get();

    return success ? 0 : 1;
}

int main()
{
    static constexpr const wchar_t* WINDOW_TITLE = L"Mafia II";
    static constexpr const wchar_t* DLL_NAME = L"VhPluginLoader.dll";

    Win32::SetConsoleWindowTitle(L"VitoHook Injector");

    std::cout << "Waiting for the game to be launched...\n";

    while (!Win32::DoesWindowExist(WINDOW_TITLE))
        Sleep(5000);

    std::cout << "The game has been detected. Injecting the trainer...\n";

    try
    {
        const HWND windowHandle = Win32::GetWindowHandle(WINDOW_TITLE);
        const HANDLE processHandle = Win32::OpenProcess(Win32::GetWindowProcessId(windowHandle));

        Win32::InjectDll(processHandle, Win32::GetCurrentExecutablePath().parent_path() / DLL_NAME);
    }
    catch (const InvalidHandleException& ex)
    {
        std::cout << "An error occurred while trying to detect the game: " << ex.what() << "\n";
        return PauseAndGetExitCode(false);
    }
    catch (const PathTooLongException& ex)
    {
        std::cout << "An error occurred while trying to resolve the path of this executable: " << ex.what() << "\n";
        return PauseAndGetExitCode(false);
    }
    catch (const DllInjectionException& ex)
    {
        std::cout << "An error occurred while trying to inject the trainer: " << ex.what() << "\n";
        return PauseAndGetExitCode(false);
    }
    catch (const std::exception& ex)
    {
        std::cout << "An error has occurred: " << ex.what() << "\n";
        return PauseAndGetExitCode(false);
    }
    catch (...)
    {
        std::cout << "An unknown error has occurred.\n";
        return PauseAndGetExitCode(false);
    }

    std::cout << "The trainer has been injected successfully. This window may now be closed.\n";
    return PauseAndGetExitCode();
}
