#pragma once

#include <Util/WString.hpp>

#include <SharedDefines.hpp>

#include <cstdint>

class SBResourceManager
{
public:
    static bool Patch();

    static SBResourceManager* GetInstance();

    static bool GetStringForResource(SBResourceManager* thisMgr, long_t id, ulong_t subid, WString* string);
    static bool THISCALL GetStringForResourceEx(SBResourceManager* thisMgr, int32_t unused, long_t id, ulong_t subid, WString* string);

private:
    SBResourceManager() = delete;
    SBResourceManager(const SBResourceManager&) = delete;
    SBResourceManager(SBResourceManager&&) = delete;
    ~SBResourceManager() = default;

    SBResourceManager& operator=(const SBResourceManager&) = delete;
    SBResourceManager& operator=(SBResourceManager&&) = delete;
};

#define sResMgr SBResourceManager::GetInstance()
