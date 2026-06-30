#include <Util/Logger.hpp>
#include <Util/WString.hpp>

#include <cstdlib>
#include <cstring>
#include <cwchar>

void WString::Assign(WString* thisString, const char* cstring, bool tidy/* = false*/)
{
    const size_t size = strlen(cstring) + 1;
    wchar_t* buffer = new wchar_t[size];

    mbstowcs(buffer, cstring, size);
    Assign(thisString, buffer, tidy);

    delete[] buffer;
}

void WString::Assign(WString* thisString, const wchar_t* wcstring, bool tidy/* = false*/)
{
    size_t size = wcslen(wcstring);

    LOG_DEBUG("[WString] Assign, string size: %u", size);

    thisString->Validate();

    if (tidy)
        Tidy(thisString);

    if (size && Expand(thisString, size, true))
    {
        wmemcpy(thisString->m_data, wcstring, size);
        thisString->m_size = size;
        thisString->m_data[size] = 0;
    }
}

wchar_t* WString::Data()
{
    return m_data;
}

size_t WString::Size() const
{
    return m_size;
}

void WString::Validate() const
{
    LOG_DEBUG("[WString] Validate, unk: %u, data: 0x%X, size: %u, capacity: %u", m_unknown0x00, reinterpret_cast<uint32_t>(&m_data), m_size, m_capacity);
}

void WString::Eos(WString* thisString, size_t length)
{
    reinterpret_cast <void (__thiscall*)(WString*, size_t)>(0x4239C0)(thisString, length);
}

bool WString::Expand(WString* thisString, size_t size, bool smth)
{
    return reinterpret_cast<bool (__thiscall*)(WString*, size_t, bool)>(0x4239E0)(thisString, size, smth);
}

void WString::Tidy(WString* thisString, bool dealloc/* = false*/)
{
    reinterpret_cast<void (__thiscall*)(WString*, bool)>(0x4238C0)(thisString, dealloc);
}
