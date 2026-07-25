#pragma once

#include <filesystem>
#include <Windows.h>
#include "GlobalIncludes/Exceptions.h"

namespace VitoHook::Utils
{
	class Win32
	{
	public:
		static inline void SetConsoleWindowTitle(std::wstring_view title) noexcept
		{
			SetConsoleTitleW(title.data());
		}

		static inline bool DoesWindowExist(std::wstring_view windowTitle) noexcept
		{
			return FindWindowW(NULL, windowTitle.data()) != NULL;
		}

		static inline HWND GetWindowHandle(std::wstring_view windowTitle)
		{
			HWND handle = FindWindowW(NULL, windowTitle.data());

			if (handle == NULL)
				throw Exceptions::InvalidHandleException{ "The handle of the specified window could not be resolved." };

			return handle;
		}

		static inline DWORD GetWindowProcessId(HWND windowHandle)
		{
			DWORD processId;
			GetWindowThreadProcessId(windowHandle, &processId);

			if (processId == NULL)
				throw Exceptions::InvalidHandleException{ "The process ID of the specified window could not be resolved." };

			return processId;
		}

		static inline HANDLE OpenProcess(DWORD processId)
		{
			HANDLE handle = ::OpenProcess(PROCESS_ALL_ACCESS, false, processId);

			if (handle == NULL)
				throw Exceptions::InvalidHandleException{ "The specified process could not be opened." };

			return handle;
		}

		static inline std::filesystem::path GetCurrentExecutablePath()
		{
			wchar_t buffer[4096];
			DWORD bufferLength = GetModuleFileNameW(NULL, buffer, MAX_PATH);

			if (bufferLength == 0 || bufferLength == MAX_PATH)
				throw Exceptions::PathTooLongException{ "The full path of this executable exceeds 4096 characters." };  // WTH?

			return std::filesystem::path{ buffer };
		}

		static void InjectDll(const HANDLE processHandle, const std::filesystem::path& dllPath)
		{
			if (!std::filesystem::exists(dllPath))
				throw Exceptions::DllInjectionException{ "The specified DLL does not exist." };

			const std::wstring pathStr = dllPath.wstring();
			const size_t pathLength = (pathStr.length() + 1) * sizeof(wchar_t);

			LPVOID allocated = VirtualAllocEx(processHandle, NULL, pathLength, MEM_COMMIT, PAGE_READWRITE);

			if (allocated == NULL)
				throw Exceptions::DllInjectionException{ "The memory for the DLL could not be reserved inside the specified process." };

			if (!WriteProcessMemory(processHandle, allocated, pathStr.c_str(), pathLength, NULL))
				throw Exceptions::DllInjectionException{ "The path of the specified DLL could not be written inside the process." };

			const HMODULE kernel32Handle = GetModuleHandleW(L"kernel32.dll");

			if (kernel32Handle == NULL)  // What the hell?
				throw Exceptions::DllInjectionException{ "The handle of 'kernel32.dll' could not be acquired." };

			const auto loadLibAddress = reinterpret_cast<LPTHREAD_START_ROUTINE>(GetProcAddress(kernel32Handle, "LoadLibraryW"));

			if (loadLibAddress == NULL)
				throw Exceptions::DllInjectionException{ "The function 'LoadLibraryW' could not be located inside 'kernel32.dll'." };

			const HANDLE thread = CreateRemoteThread(processHandle, NULL, 0, loadLibAddress, allocated, 0, NULL);

			if (thread == NULL)
				throw Exceptions::DllInjectionException{ "The remote thread could not be created inside the specified process." };

			WaitForSingleObject(thread, INFINITE);  // Wait for the thread to inject the DLL

			DWORD exitCode;
			GetExitCodeThread(thread, &exitCode);

			VirtualFreeEx(processHandle, allocated, 0, MEM_RELEASE);
			CloseHandle(thread);

			if (exitCode == 0)
				throw Exceptions::DllInjectionException{ std::format("The exit code ({}) of the remote thread denotes failure.", exitCode).c_str() };
		}
	};
}
