#pragma once
#include "../../Macros.h"
#include "Entity.h"

namespace VitoHook::VitoSDK::Mafia::Entities
{
	BEGIN_ALIGN_ONE
	class ActorInventory
	{
	private:
		DEFINE_GAME_FUNCTION(InternalAddWeapon, __thiscall, 0x55B030, bool, ActorInventory* base, int weaponId, int ammoCount);
		DEFINE_GAME_FUNCTION(InternalAddMoney, __thiscall, 0x55B060, void, ActorInventory* base, uint64_t a2);

	public:
		// Adds the specified weapon to the inventory of this actor.
		inline bool AddWeapon(int weaponId, int ammoCount) noexcept
		{
			return InternalAddWeapon(this, weaponId, ammoCount);
		}

		// Adds the specified amount of money to the inventory of this actor, in cents.
		// You may pass a negative number to deduct money instead.
		inline void AddMoney(int64_t amount) noexcept
		{
			InternalAddMoney(this, amount);
		}
	};
	END_ALIGN

	class Car;  // I'm done with this circular inclusion bullcrap

	BEGIN_ALIGN_ONE
	class Actor : public Entity
	{
	public:
		PAD(0, 0x60);
		Car* const currentCar;  // +0x64: Gets the current vehicle this actor is sitting in.
		PAD(1, 0x38);
		ActorInventory* const inventory;  // +0xA0: Gets the inventory of this actor.
		PAD(2, 0x2C);
		float health;  // +0xD0: Gets or sets the current health of this actor. Setting this to zero or below won't kill the actor.
		PAD(3, 0x14);
		bool cannotTakeDamage;  // +0xE8: If set to true, this actor can be attacked, but their health won't drop.
		PAD(4, 0x1);
		bool cannotDie;  // +0xEA: If set to true, this actor can be attacked, but can't die.
		PAD(5, 0x1);
		bool cannotBeAttacked;  // +0xEC: If set to true, this actor can't be attacked and the crosshair will turn green when aiming at this actor. However they can still take damage from other sources.
	};
	END_ALIGN
}


