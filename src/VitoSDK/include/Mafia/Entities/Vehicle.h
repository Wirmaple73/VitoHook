#pragma once
#include "../../Macros.h"
#include "Entity.h"

namespace VitoHook::VitoSDK::Mafia::Entities
{
	class Actor;

	BEGIN_ALIGN_ONE
	struct VehicleSeat
	{
		PAD(0, 0x4);
		Actor* const occupant;  // +0x4: Gets the actor occupying this seat.
	};
	END_ALIGN

	enum class VehicleSeatIndex
	{
		Driver = 0
	};

	BEGIN_ALIGN_ONE
	class Vehicle : public Entity
	{
	public:
		// vtable[57]: Gets the total number of seats in this vehicle.
		int GetSeatCount() const noexcept;

		// vtable[59]: Gets the specified seat in this vehicle.
		VehicleSeat* GetSeat(VehicleSeatIndex index) const noexcept;
	};
	END_ALIGN
}
