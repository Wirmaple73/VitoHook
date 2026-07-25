#pragma once
#include <vector>
#include <Windows.h>
#include "../../Macros.h"

// Virtual protection needs to be turned off to override instructions
#define VP_OFF(size) DWORD oldProtect; SetVirtualProtect(address, size, PAGE_EXECUTE_READWRITE, oldProtect)
#define VP_ON(size) SetVirtualProtect(address, size, oldProtect, oldProtect)

namespace VitoHook::VitoSDK::Core::Memory
{
	struct Instruction
	{
	private:
		const uintptr_t address;
        const std::vector<char> originalBytes;

		static inline bool SetVirtualProtect(uintptr_t address, size_t size, DWORD newProtect, DWORD& oldProtect)
		{
            // If this ever returns false, something nasty is going on
			return VirtualProtect(reinterpret_cast<LPVOID>(address), size, newProtect, &oldProtect);
		}

	public:
        inline explicit Instruction(const uintptr_t rva, const std::initializer_list<char>& originalBytes)
            : address{ RESOLVE_ADDRESS(rva) }, originalBytes{ originalBytes } {}

        // Replaces the current instruction with the supplied bytes.
        inline void Apply(const std::initializer_list<char>& patchBytes) const
        {
            VP_OFF(patchBytes.size());
            std::memcpy(reinterpret_cast<void*>(address), patchBytes.begin(), patchBytes.size());

            VP_ON(patchBytes.size());
        }

        // Restores the original bytes.
        inline void Restore() const
        {
            VP_OFF(originalBytes.size());
            std::memcpy(reinterpret_cast<void*>(address), originalBytes.data(), originalBytes.size());

            VP_ON(originalBytes.size());
        }

        // NOPs (deactivates) the current instruction.
        inline void Nop() const
        {
            VP_OFF(originalBytes.size());
            std::memset(reinterpret_cast<void*>(address), 0x90, originalBytes.size());  // 0x90: NOP

            VP_ON(originalBytes.size());
        }
	};
}

#undef VP_OFF
#undef VP_ON
