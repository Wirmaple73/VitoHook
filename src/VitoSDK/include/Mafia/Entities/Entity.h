#pragma once
#include "../../Macros.h"
#include "../Common/HasVTable.h"
#include "../Math/Vector3.h"
#include "../Data/VTables.h"

namespace VitoHook::VitoSDK::Mafia::Entities
{
	enum class EntityType
	{
		Ped, Car, Player, Unknown
	};

	BEGIN_ALIGN_ONE
	class Entity : public Common::HasVTable
	{
	public:
		// Gets the type of this entity.
		inline EntityType GetType() const noexcept
		{
			// In order to know which type of entity we're dealing with, the hacky but most reliable way
			// is to check the vtable

			switch (reinterpret_cast<uintptr_t>(vtable))
			{
				case Data::VTables::Ped:
					return EntityType::Ped;

				case Data::VTables::Car:
					return EntityType::Car;

				case Data::VTables::Player:
					return EntityType::Player;

				default:
					return EntityType::Unknown;
			}
		}

		void SetPosition(const Math::Vector3* position) noexcept;
		void SetPosition(const Math::Vector3& position) noexcept;
	};
	END_ALIGN
}
