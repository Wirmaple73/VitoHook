#pragma once
#include "../../Macros.h"

namespace VitoHook::VitoSDK::Mafia::Data
{
	BEGIN_ALIGN_ONE
	struct HealthRegeneration  // Represents the player health regeneration struct.
	{
		// No vtable

		PAD(0, 0x4);
		float minHealth;  // +0x4: Gets or sets the minimum health the player can regenerate.
		PAD(1, 0x14);
		float maxHealth;  // +0x1C: Gets or sets the maximum health the player can regenerate.
		PAD(2, 0x4);
		float secondsSinceLastDamage;  // +0x24: Gets or sets the seconds elapsed since the last damage dealt to the player.

		static inline HealthRegeneration* Instance = reinterpret_cast<HealthRegeneration*>(RESOLVE_ADDRESS(0x16B4BB0));
	};
	END_ALIGN
}
