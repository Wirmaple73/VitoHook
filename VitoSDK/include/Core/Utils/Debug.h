#pragma once
#include <debugapi.h>
#include <sstream>
#include <string_view>

namespace VitoHook::VitoSDK::Core::Utils
{
    class DebugStream
    {
    public:
        template<typename T>
        inline DebugStream& operator <<(const T& value) noexcept
        {
            OutputDebugStringW((std::wostringstream{} << value).str().c_str());
            return *this;
        }
    };

    static inline DebugStream DebugOutput{};
}
