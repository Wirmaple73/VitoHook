#include "Vehicle.h"
#include "Actor.h"

using namespace VitoHook::VitoSDK::Mafia::Entities;

int Vehicle::GetSeatCount() const noexcept
{
	return VIRTUAL_CALL(57, int, const Vehicle* base)(this);
}

VehicleSeat* Vehicle::GetSeat(VehicleSeatIndex index) const noexcept
{
	return VIRTUAL_CALL(59, VehicleSeat*, const Vehicle* base, VehicleSeatIndex index)(this, index);
}
