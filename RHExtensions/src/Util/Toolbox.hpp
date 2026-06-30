#pragma once

#include <SharedDefines.hpp>

#include <cstdint>

// some forward declarations
class WString;

class Toolbox
{
public:
    static int32_t __cdecl ExtractHunk();
    static WString* __cdecl GetMenuText(WString* string, uint32_t value);

private:
    Toolbox() = delete;
    Toolbox(const Toolbox&) = delete;
    Toolbox(Toolbox&&) = delete;
    ~Toolbox() = delete;

    Toolbox& operator=(const Toolbox&) = delete;
    Toolbox& operator=(Toolbox&&) = delete;
};
