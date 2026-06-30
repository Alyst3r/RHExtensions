#include<Util/Toolbox.hpp>

int32_t __cdecl Toolbox::ExtractHunk()
{
    return reinterpret_cast<int32_t (_cdecl*)()>(0x4096B0)();
}

WString* __cdecl Toolbox::GetMenuText(WString* string, uint32_t value)
{
    return reinterpret_cast<WString* (__cdecl*)(WString*, uint32_t)>(0x5E23D0)(string, value);
}
