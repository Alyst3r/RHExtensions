#pragma once

#include <Util/WString.hpp>

#include <SharedDefines.hpp>

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <unordered_map>

class OverrideManager
{
public:
    static OverrideManager* GetInstance();

    void Initialize();
    bool InitializeFilesystem();

    bool LoadStringTableIndex();
    void LoadStringResources();

    bool GetStringForResource(long_t id, ulong_t subid, WString* string);

private:
    std::unordered_map<long_t, std::string> m_stringKeys;
    std::unordered_map<std::string, std::map<long_t, std::string>> m_stringMap;

    OverrideManager() = default;
    OverrideManager(const OverrideManager&) = delete;
    OverrideManager(OverrideManager&&) = delete;
    ~OverrideManager() = default;

    bool GetResourceKey(long_t value, std::string& key);

    OverrideManager& operator=(const OverrideManager&) = delete;
    OverrideManager& operator=(OverrideManager&&) = delete;
};

#define sOvrMgr OverrideManager::GetInstance()
