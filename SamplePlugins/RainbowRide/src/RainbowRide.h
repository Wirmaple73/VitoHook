#pragma once
#include "VitoSDK/include/IPlugin.h"

namespace VitoHook::SamplePlugins
{
	class RainbowRide : public VitoSDK::IPlugin
	{
		bool shouldTerminate = false;

		void Update(float deltatime) noexcept override;
		inline virtual bool ShouldTerminate() const noexcept { return shouldTerminate; }
	};
}
