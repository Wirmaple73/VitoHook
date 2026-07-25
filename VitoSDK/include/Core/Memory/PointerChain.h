#pragma once
#include <vector>

namespace VitoHook::VitoSDK::Core::Memory
{
	template<typename T>
	struct PointerChain
	{
	private:
		T* const baseAddress;
		const std::vector<int> offsets;

		inline explicit PointerChain(uintptr_t absoluteAddress, const std::initializer_list<int>& offsets) noexcept
			: baseAddress{ reinterpret_cast<T*>(absoluteAddress) }, offsets{ offsets } {}

	public:
		static inline PointerChain<T> FromRva(uintptr_t rva, const std::initializer_list<int>& offsets) noexcept
		{
			return PointerChain{ RESOLVE_ADDRESS(rva), offsets };
		}

		static inline PointerChain<T> FromAbsolute(uintptr_t absoluteAddress, const std::initializer_list<int>& offsets) noexcept
		{
			return PointerChain{ absoluteAddress, offsets };
		}

		// Walks the pointer chain and returns the resolved absolute address.
		T* Resolve() const noexcept
		{
			uintptr_t address = reinterpret_cast<uintptr_t>(baseAddress);

			for (const int offset : offsets)
			{
				address = *reinterpret_cast<uintptr_t*>(address);
				address += offset;
			}

			return reinterpret_cast<T*>(address);
		}
	};
}
