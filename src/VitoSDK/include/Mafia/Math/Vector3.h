#pragma once
#include <cmath>
#include "../../Macros.h"

namespace VitoHook::VitoSDK::Mafia::Math
{
	BEGIN_ALIGN_ONE
	struct Vector3
	{
		float X, Y, Z;

		constexpr explicit Vector3(float x, float y, float z) noexcept : X{ x }, Y{ y }, Z{ z } {}

		inline float GetDistanceTo(const Vector3& v) const noexcept
		{
			const float dx = X - v.X;
			const float dy = Y - v.Y;
			const float dz = Z - v.Z;

			return std::sqrtf(dx * dx + dy * dy + dz * dz);
		}
	};
	END_ALIGN
}
