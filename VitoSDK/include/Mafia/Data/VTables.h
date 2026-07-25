#pragma once
#include "../../Macros.h"

#define DEFINE_VTABLE(objectName, absoluteAddress) static constexpr inline uintptr_t objectName = absoluteAddress;

namespace VitoHook::VitoSDK::Mafia::Data
{
	BEGIN_ALIGN_ONE
	struct VTables  // Contains addresses of vtables for identifying game objects.
	{
		// No vtable, not a real object

		DEFINE_VTABLE(Car, 0x18F7F80);
		DEFINE_VTABLE(Player, 0x18F14B8);
		DEFINE_VTABLE(Ped, 0x1967058);
	};
	END_ALIGN
}

#undef DEFINE_VTABLE
