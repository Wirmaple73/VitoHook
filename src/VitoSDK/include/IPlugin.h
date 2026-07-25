#pragma once
#include <string>

namespace VitoHook::VitoSDK
{
    // Represents the class every plugin needs to implement.
    class IPlugin
    {
    public:
        // Called when this plugin is initially loaded.
        virtual void OnLoad() noexcept {}

        // Called when this plugin is terminated.
        virtual void OnTerminate() noexcept {}

        // Called every frame for this plugin. 'deltatime' is measured in seconds.
        virtual void Update(float deltatime) noexcept {}

        // Returns a value indicating whether this plugin should be terminated now.
        virtual bool ShouldTerminate() const noexcept { return false; }

        virtual ~IPlugin() noexcept = default;
    };
}
