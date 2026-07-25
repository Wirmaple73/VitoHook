#pragma once
#include <vector>

namespace VitoHook::VitoSDK::Mafia
{
	namespace Entities
	{
		class Player;
		class Entity;
	}

	class World
	{
	public:
		static Entities::Player* const GetPlayer() noexcept;

		static std::vector<Entities::Entity*> GetAllEntities() noexcept;
	};
}
