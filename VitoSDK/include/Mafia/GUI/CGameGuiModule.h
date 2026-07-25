#pragma once
#include "../../Macros.h"
#include "../Common/HasVTable.h"

namespace VitoHook::VitoSDK::Mafia::GUI
{
	BEGIN_ALIGN_ONE
	struct CGameGuiModule : public Common::HasVTable
	{
		PAD(0, 0x174D);
		const bool isPaused;  // +0x1751: Gets a value indicating whether the game is paused, in the main menu, etc.

		static inline const CGameGuiModule* const instance = reinterpret_cast<CGameGuiModule*>(RESOLVE_ADDRESS(0x16B64F0));
	};
	END_ALIGN
}

