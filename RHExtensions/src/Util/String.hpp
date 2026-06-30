/*
* Wrapper for engine-side std::string
* useful when you need to operate on strings from exe
*/

#pragma once

#include <SharedDefines.hpp>

#include <cstdint>

class String
{
public:
    static void Assign(String* thisString, const char* cstring, bool tidy = false);
    static void Assign(String* thisString, const wchar_t* wcstring, bool tidy = false);

    char* Data();
    size_t Size() const;

    void Validate() const;

private:
    uint32_t m_unknown0x00;
    char* m_data;
    size_t m_size;
    size_t m_capacity;

    String() = delete;
    String(const String&) = delete;
    String(String&&) = delete;
    ~String() = default;

    static void Eos(String* thisString, size_t length);
    static bool Expand(String* thisString, size_t size, bool smth);
    static void Tidy(String* thisString, bool dealloc = false);

    String& operator=(const String&) = delete;
    String& operator=(String&&) = delete;
};
