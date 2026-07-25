#pragma once
#include "../../Macros.h"

namespace VitoHook::VitoSDK::Mafia::Common
{
	BEGIN_ALIGN_ONE
	struct HasVTable
	{
		uintptr_t** vtable;
	};
	END_ALIGN
}
