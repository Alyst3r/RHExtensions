#pragma once

#include <SharedDefines.hpp>

#include <cstdint>

class Toolbox
{
public:
    static int32_t __cdecl ExtractHunk();

private:
    Toolbox() = delete;
    Toolbox(const Toolbox&) = delete;
    Toolbox(Toolbox&&) = delete;
    ~Toolbox() = delete;

    Toolbox& operator=(const Toolbox&) = delete;
    Toolbox& operator=(Toolbox&&) = delete;
};
