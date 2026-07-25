#pragma once
#include "../../Macros.h"

namespace VitoHook::VitoSDK::Mafia::Data
{
	BEGIN_ALIGN_ONE
	struct TimeScale  // Represents the game's global time scale.
	{
	private:
		DEFINE_GAME_FUNCTION(InternalApplyTimeScale, __thiscall, 0xD67480, void, TimeScale* base, float newScale, float blendDuration);

	public:
		// No vtable

		// +0x0: Gets or sets the game's global time scale.
		// For example, this returns 1.0 in normal gameplay and 0.4 when the player dies.
		// You're suggested to call ApplyTimeScale for more control instead of manually setting this field.
		float timeScale;

		float float4;
		float float8;  // Blend duration?
		float floatC;
		float float10;
		float float14;

		static inline TimeScale* instance = *reinterpret_cast<TimeScale**>(RESOLVE_ADDRESS(0x16BE8C0));

		// Sets the global time scale.
		// 'blendDuration' is measured in seconds. A value of 0 will instantly set the time scale without any blending.
		// Warning: A value of 0 or smaller will crash the game! Big values like 10 may cause instability and crashing.
		void ApplyTimeScale(float newScale, float blendDuration) noexcept;
	};
	END_ALIGN
}
