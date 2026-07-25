#pragma once
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace VitoHook::VitoSDK::Core::Memory
{
	class CurrentModule
	{
	public:
		static inline const uintptr_t BaseAddress = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));

		static inline uintptr_t Resolve(const uintptr_t rva) noexcept
		{
			return BaseAddress + rva;
		}
	};
}
