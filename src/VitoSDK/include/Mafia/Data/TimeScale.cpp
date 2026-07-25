#include "TimeScale.h"

using namespace VitoHook::VitoSDK::Mafia::Data;

void TimeScale::ApplyTimeScale(float newScale, float blendDuration) noexcept
{
	InternalApplyTimeScale(this, newScale, blendDuration);
}
