#pragma once
#include "../../Macros.h"

namespace VitoHook::VitoSDK::Mafia::Data
{
	// Provides static fields to control the global speed limit for cars.
	struct SpeedLimit
	{
		// No vtable. Not a real object.

		// Controls the global speed limit for driving in the city.
		// This affects both player and NPC vehicles, and affects the threshold for speeding fines.
		// Changing this will modify the overall speed of city cars.
		// Exact default value: 17.777f (corresponds to 40 km/h)
		static inline float* citySpeedLimit = reinterpret_cast<float*>(RESOLVE_ADDRESS(0x168E9B4));

		// Controls the global speed limit for driving in the highway.
		// This affects both player and NPC vehicles, and affects the threshold for speeding fines.
		// Changing this will modify the overall speed of cars in the highway.
		// Exact default value: 31.111f (corresponds to 70 km/h)
		static inline float* highwaySpeedLimit = reinterpret_cast<float*>(RESOLVE_ADDRESS(0x168E9B8));
	};
}
