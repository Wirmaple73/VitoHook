#pragma once
#include "../../Macros.h"
#include "Actor.h"

namespace VitoHook::VitoSDK::Mafia::Entities
{
	// (Bitfield) For example, running or sprinting forward gives only 'Forward'. Walking left gives 'Left | Walking'.
	// This doesn't always necessarily mean the player is moving.
	enum class InputDirection
	{
		Right = 1 << 19,
		Left = 1 << 20,
		Forward = 1 << 21,
		Backward = 1 << 22,
		Walking = 1 << 23
	};

	BEGIN_ALIGN_ONE
	struct Movement
	{
		PAD(0, 0xA4);
		const InputDirection inputDir;  // 0xA4: Gets the player input direction.
	};
	END_ALIGN

	class Ped;

	BEGIN_ALIGN_ONE
	class Player : public Actor
	{
	public:
		PAD(0, 0x153);
		Movement movement;  // +0x240: Gets the player movement struct.

		PAD(1, 0x48);
		Ped* const currentAimTarget;  // +0x330: Gets the current ped the player is aiming at. If the ped is dead or in a car, nullptr is returned.
	};
	END_ALIGN
}
