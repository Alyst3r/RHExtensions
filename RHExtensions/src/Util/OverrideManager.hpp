#pragma once

#include <Util/Well512.hpp>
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

    static uint32_t Random();
    static uint32_t RandomLow();
    static uint32_t __cdecl GetNewRNGSeed(uint32_t);
    static void __cdecl SetSeed(uint32_t seed);

    void PatchRNG();

    void Initialize();
    bool InitializeFilesystem();

    bool LoadStringTableIndex();
    void LoadStringResources();
    void LoadPeasantNamesResources();

    bool GetStringForResource(long_t id, ulong_t subid, WString* string);

    bool GetPeasantFirstName(WString* wstring);
    bool GetPeasantSurname(WString* wstring);

private:
    std::unordered_map<long_t, std::string> m_stringKeys;
    std::unordered_map<std::string, std::map<long_t, std::string>> m_stringMap;

    std::vector<std::string> m_peasantFirstNames;
    std::vector<std::string> m_peasantSurnames;

    Well512 m_random;

    OverrideManager() = default;
    OverrideManager(const OverrideManager&) = delete;
    OverrideManager(OverrideManager&&) = delete;
    ~OverrideManager() = default;

    bool GetResourceKey(long_t value, std::string& key);

    OverrideManager& operator=(const OverrideManager&) = delete;
    OverrideManager& operator=(OverrideManager&&) = delete;
};

#define sOvrMgr OverrideManager::GetInstance()
