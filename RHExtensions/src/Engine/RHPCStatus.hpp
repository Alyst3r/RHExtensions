#pragma once

#include <SharedDefines.hpp>

#include <Util/WString.hpp>

class RHPCStatus
{
public:
    static bool Patch();

    static WString* __cdecl GetMenuText(WString* string, uint32_t value);

private:
    RHPCStatus() = delete;
    RHPCStatus(const RHPCStatus&) = delete;
    RHPCStatus(RHPCStatus&&) = delete;
    ~RHPCStatus() = delete;

    RHPCStatus& operator=(const RHPCStatus&) = delete;
    RHPCStatus& operator=(RHPCStatus&&) = delete;
};
