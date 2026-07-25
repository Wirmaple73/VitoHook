#pragma once
#include "Core/Memory/CurrentModule.h"

#define RESOLVE_ADDRESS(rva) VitoHook::VitoSDK::Core::Memory::CurrentModule::Resolve(rva)

#define DEFINE_GAME_FUNCTION(name, convention, rva, returnType, ...) \
    static inline auto name = reinterpret_cast<returnType(convention*) (__VA_ARGS__)>(RESOLVE_ADDRESS(rva))

#define VIRTUAL_CALL(vtableIndex, returnType, ...) \
reinterpret_cast<returnType (__thiscall*)(__VA_ARGS__)>(vtable[vtableIndex])

#define PAD(id, size) char _padding##id[size];

#define BEGIN_ALIGN_ONE __pragma(pack(push, 1))
#define END_ALIGN   __pragma(pack(pop))
