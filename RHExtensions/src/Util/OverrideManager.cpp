#include <Util/Logger.hpp>
#include <Util/OverrideManager.hpp>
#include <Util/TOML.hpp>

#include <utility>

OverrideManager* OverrideManager::GetInstance()
{
    static OverrideManager instance;

    return &instance;
}

void OverrideManager::Initialize()
{
    LOG_INFO("[OverrideManager] Initializing...");

    if (!InitializeFilesystem())
        return;

    if (LoadStringTableIndex())
        LoadStringResources();
}

bool OverrideManager::InitializeFilesystem()
{
    std::string path("Override/");
    std::filesystem::path filepath(path);

    LOG_INFO("[OverrideManager] Initializing custom data directory.");

    if (!std::filesystem::exists(filepath))
    {
        LOG_INFO("[OverrideManager] \"%s\" does not exist. Creating path.", path.c_str());

        std::filesystem::create_directory(filepath);

        return false;
    }

    if (std::filesystem::is_empty(filepath))
    {
        LOG_INFO("[OverrideManager] \"%s\" directory is empty.", path.c_str());

        return false;
    }

    path += "StringTableIndex.toml";

    if (!std::filesystem::exists(std::filesystem::path(path)))
    {
        LOG_INFO("[OverrideManager] \"%s\" does not exist. Overrides will not take any effect.", path.c_str());

        return false;
    }

    return true;
}

bool OverrideManager::LoadStringTableIndex()
{
    std::string path = "Override/StringTableIndex.toml";
    std::filesystem::path filepath(path);
    std::ifstream file(filepath);

    LOG_INFO("[OverrideManager] Initializing resource indices.");

    if (!file.is_open())
    {
        LOG_ERROR("[OverrideManager] Unable to open file: \"%s\"", path.c_str());

        return false;
    }

    uint32_t count = 0;
    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '[' || line[0] == '#')
            continue;

        std::pair<long_t, std::string> parsedLine = TOML::ParseLineWithIntKey(line);

        if (parsedLine.first <= -1)
        {
            LOG_WARN("[OverrideManager] Key \"%i\" in file \"%s\" is out of range, valid values are between 0 - %i. Skipping line.", parsedLine.first, path.c_str(), INT32_MAX);

            continue;
        }

        if (m_stringKeys.find(parsedLine.first) != m_stringKeys.end())
        {
            LOG_WARN("[OverrideManager] Duplicate key \"%i\" in file: \"%s\"", parsedLine.first, path.c_str());

            continue;
        }

        count++;

        m_stringKeys.emplace(std::move(parsedLine));
    }

    if (!count)
        return false;

    return true;
}

void OverrideManager::LoadStringResources()
{
    for (const auto& entry : m_stringKeys)
    {
        std::string path = "Override/" + entry.second + ".toml";
        std::filesystem::path filepath(path);
        std::ifstream file(path);

        if (!std::filesystem::exists(filepath))
        {
            LOG_ERROR("[OverrideManager] File \"%s\" does not exist.", path.c_str());

            return;
        }

        if (!file.is_open())
        {
            LOG_ERROR("[OverrideManager] Unable to open file: \"%s\"", path.c_str());

            return;
        }

        std::map<long_t, std::string> stringMap;
        std::string line;
        std::string key(filepath.stem().string());

        while (std::getline(file, line))
        {
            if (line.empty() || line[0] == '[' || line[0] == '#')
                continue;

            std::pair<long_t, std::string> parsedLine = TOML::ParseLineWithIntKey(line);

            LOG_DEBUG("[OverrideManager] LoadStringResources, file: %s, pair first: %i, pair second: %s", path.c_str(), parsedLine.first, parsedLine.second.c_str());

            if (parsedLine.first <= -1)
            {
                LOG_WARN("[OverrideManager] Key \"%i\" in file \"%s\" is out of range, valid values are between 0 - %i. Skipping line.", parsedLine.first, path.c_str(), INT32_MAX);

                continue;
            }

            if (stringMap.find(parsedLine.first) != stringMap.end())
            {
                LOG_WARN("[OverrideManager] Duplicate key \"%i\" in string map", parsedLine.first);

                continue;
            }

            stringMap.emplace(std::move(parsedLine));
        }

        if (!stringMap.empty())
            m_stringMap.emplace(std::make_pair(key, stringMap));
    }
}

bool OverrideManager::GetStringForResource(long_t id, ulong_t subid, WString* string)
{
    std::string resourceName;

    if (!GetResourceKey(id, resourceName))
    {
        LOG_DEBUG("[OverrideManager] Resource table id \"%i\" not found.", id);

        return false;
    }

    const auto& key = m_stringMap.find(resourceName);

    if (key == m_stringMap.end())
    {
        LOG_DEBUG("[OverrideManager] Resource \"%s\" not found.", resourceName.c_str());

        return false;
    }

    const auto& resource = key->second.find(subid);

    if (resource == key->second.end())
    {
        LOG_DEBUG("[OverrideManager] Resource id \"%i\" not found.", subid);

        return false;
    }

    WString::Assign(string, resource->second.c_str());

    return true;
}

bool OverrideManager::GetResourceKey(long_t value, std::string& key)
{
    const auto& pair = m_stringKeys.find(value);

    if (pair == m_stringKeys.end())
        return false;

    key = pair->second;

    return true;
}
