#include "Entity.h"

using namespace VitoHook::VitoSDK::Mafia::Entities;

void Entity::SetPosition(const Math::Vector3* position) noexcept
{
	VIRTUAL_CALL(31, void, Entity* base, const Math::Vector3* position)(this, position);
}

void Entity::SetPosition(const Math::Vector3& position) noexcept
{
	SetPosition(&position);
}
