/*
* Wrapper for engine-side std::wstring
* useful when you need to operate on wide strings from exe
*/

#pragma once

#include <SharedDefines.hpp>

#include <cstdint>

class WString
{
public:
    static void Assign(WString* thisString, const char* cstring, bool tidy = false);
    static void Assign(WString* thisString, const wchar_t* wcstring, bool tidy = false);

    wchar_t* Data();
    size_t Size() const;

    void Validate() const;

private:
    uint32_t m_unknown0x00;
    wchar_t* m_data;
    size_t m_size;
    size_t m_capacity;

    WString() = delete;
    WString(const WString&) = delete;
    WString(WString&&) = delete;
    ~WString() = default;

    static bool Expand(WString* thisString, size_t size, bool smth);
    static void Eos(WString* thisString, size_t length);
    static void Tidy(WString* thisString, bool dealloc = false);

    WString& operator=(const WString&) = delete;
    WString& operator=(WString&&) = delete;
};
