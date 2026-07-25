#pragma once
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include "../../Macros.h"
#include "../Common/HasVTable.h"
#include "Vehicle.h"

namespace VitoHook::VitoSDK::Mafia::Entities
{
	BEGIN_ALIGN_ONE
	class CarComponent : public Common::HasVTable
	{
		PAD(0, 0x1E8);

		// +0x1EC: Gets this car's current speed (scalar). A full stop may not always return exactly zero. The value is always positive, even when reversing.
		// Tip: Multiply by 2.25 to get the speed in km/h.
		float speed;

		PAD(1, 0x46C);
		const float primaryColorRed;  // +0x65C: Gets the red component of this car's primary color. The value ranges from 0.0 to 1.0 (which is 0 to 255 in RGB).
		const float primaryColorGreen;  // +0x660: Gets the green component of this car's primary color. The value ranges from 0.0 to 1.0 (which is 0 to 255 in RGB).
		const float primaryColorBlue;  // +0x664: Gets the blue component of this car's primary color. The value ranges from 0.0 to 1.0 (which is 0 to 255 in RGB).

		const float secondaryColorRed;  // +0x668: Gets the red component of this car's secondary color. The value ranges from 0.0 to 1.0 (which is 0 to 255 in RGB).
		const float secondaryColorGreen;  // +0x66C: Gets the green component of this car's secondary color. The value ranges from 0.0 to 1.0 (which is 0 to 255 in RGB).
		const float secondaryColorBlue;  // +0x670: Gets the blue component of this car's secondary color. The value ranges from 0.0 to 1.0 (which is 0 to 255 in RGB).

		const float dirtiness;  // +0x674: Gets this car's dirtiness value.

		PAD(2, 0x1C0);
		const char* const plate;  // +0x838: Gets the car's license plate (like "EX-132"). The license plate is always at most 6 characters long.
	
		PAD(3, 0x1C);
		int currentGear;  // +0x858: Gets this car's current gear (-1, 1, 2, 3, etc). A value of -1 indicates the car is reversing.
	};
	END_ALIGN

	enum class CarFlags1
	{
		Exploded = 1 << 7
	};

	DEFINE_ENUM_FLAG_OPERATORS(CarFlags1)

	BEGIN_ALIGN_ONE
	class Car : public Vehicle
	{
	public:
		PAD(0, 0xA4);
		CarComponent component;  // 0xA8: Gets this car's component struct.

		PAD(1, 0x3A4);
		CarFlags1 flags1;  // 0xCA8: Gets or sets this car's flags (explosion flag and more).
	};
	END_ALIGN
}
