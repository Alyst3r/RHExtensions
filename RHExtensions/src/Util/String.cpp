#include <Util/Logger.hpp>
#include <Util/String.hpp>

#include <cstdlib>
#include <cstring>
#include <cwchar>

void String::Assign(String* thisString, const char* cstring)
{
    size_t size = strlen(cstring);

    LOG_DEBUG("[String] Assign, string size: %u", size);

    if (size && Expand(thisString, size, true))
    {
        memcpy(thisString->m_data, cstring, size);
        Eos(thisString, size);
    }
}

void String::Assign(String* thisString, const wchar_t* wcstring)
{
    const size_t size = wcslen(wcstring) + 1;
    char* buffer = new char[size];

    wcstombs(buffer, wcstring, size);
    Assign(thisString, buffer);

    delete[] buffer;
}

void String::Eos(String* thisString, size_t length)
{
    reinterpret_cast<int32_t(__thiscall*)(String*, size_t)>(0x402260)(thisString, length);
}

bool String::Expand(String* thisString, size_t size, bool smth)
{
    return reinterpret_cast<bool (__thiscall*)(String*, size_t, bool)>(0x402280)(thisString, size, smth);
}

void String::Tidy(String* thisString, bool dealloc/* = false*/)
{
    reinterpret_cast<void (__thiscall*)(String*, bool)>(0x401EE0)(thisString, dealloc);
}
