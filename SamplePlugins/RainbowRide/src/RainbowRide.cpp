#include "RainbowRide.h"
#include "VitoSDK/include/Mafia/World.h"
#include "VitoSDK/include/Mafia/Entities/Player.h"
#include "VitoSDK/include/Mafia/Entities/Vehicle.h"
#include "VitoSDK/include/Mafia/Entities/Car.h"
#include "VitoSDK/include/Mafia/Entities/Ped.h"
#include "VitoSDK/include/Mafia/Entities/Entity.h"

using namespace VitoHook::SamplePlugins;
using namespace VitoHook::VitoSDK::Mafia;
using namespace VitoHook::VitoSDK::Mafia::Entities;

void RainbowRide::Update(float deltatime) noexcept
{
	static constexpr Math::Vector3 position{ 300.0f, 300.0f, 100.0f };

	auto* player = World::GetPlayer();

	if (!player)
		return;

	if (GetAsyncKeyState('X') & 0x8000)
	{
		player->inventory->AddWeapon(11, 500);
		player->inventory->AddMoney(-10);

		while (GetAsyncKeyState('X') & 0x8000)
			Sleep(100);
	}

	return;

	auto entities = World::GetAllEntities();

	for (Entity* ent : entities)
	{
		if (ent->GetType() != EntityType::Car)
			continue;

		if (player->currentCar && player->currentCar == ent)
			continue;

		ent->SetPosition(&position);
	}
}
