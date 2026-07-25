#include "../Macros.h"
#include "Entities/Entity.h"
#include "Entities/Player.h"
#include "Entities/Car.h"
#include "World.h"

using namespace VitoHook::VitoSDK::Mafia;
using namespace VitoHook::VitoSDK::Mafia::Entities;

Player* const World::GetPlayer() noexcept
{
	// mafia2.exe+16B4C9C = mafia2.exe+18BE930 = mafia2.exe+18BFF04 = pointer to the current player
	// Preferably 18BFF04 since it becomes zero when quitting to the main menu and it's referenced more

	return *reinterpret_cast<Entities::Player**>(RESOLVE_ADDRESS(0x18BFF04));
}

std::vector<Entity*> World::GetAllEntities() noexcept
{
    std::vector<Entity*> entities;

    // Stolen off mafia2.exe+1ACAE0
    // Not sure what the hell is going on here, but who cares when I've hit the gold mine??

    uintptr_t* base = *reinterpret_cast<uintptr_t**>(RESOLVE_ADDRESS(0x16BE7DC));  // Entity manager?

    for (uint32_t i = 0; i < static_cast<uint32_t>(*(base + 76) + ((*(base + 79) - *(base + 78)) >> 3)); i++)
    {
        Entity* ent;

        if (i >= 2000)
            ent = *reinterpret_cast<Car**>(*(base + 78) + 8 * i - 16000);
        else
            ent = reinterpret_cast<Car*>(*(base + i + 81));

        entities.push_back(ent);
    }

    return entities;
}
