#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/OverrideManager.hpp>
#include <Util/TOML.hpp>
#include <Util/Util.hpp>

#include <utility>

OverrideManager* OverrideManager::GetInstance()
{
    static OverrideManager instance;

    return &instance;
}

uint32_t OverrideManager::Random()
{
    LOG_DEBUG("[OverrideManager] Random called");

    return sOvrMgr->m_random();
}

uint32_t OverrideManager::RandomLow()
{
    LOG_DEBUG("[OverrideManager] RandomLow called");

    return sOvrMgr->m_random() & 0x7FFF;
}

uint32_t __cdecl OverrideManager::GetNewRNGSeed(uint32_t)
{
    LOG_DEBUG("[OverrideManager] GetNewRNGSeed called");

    return sOvrMgr->m_random.GetNewSeed();
}

void __cdecl OverrideManager::SetSeed(uint32_t seed)
{
    LOG_DEBUG("[OverrideManager] SetSeed called");

    sOvrMgr->m_random.Seed(seed);
}

void OverrideManager::PatchRNG()
{
    LOG_INFO("[OverrideManager] Patching Pseudo-random Number Generator function calls.");

    if (!Util::OverwriteCallAtAddress(reinterpret_cast<void*>(0x414AB8), &GetNewRNGSeed))
        LOG_ERROR("[OverrideManager] Unable to patch time() call");

    if (!Util::OverwriteCallAtAddress(reinterpret_cast<void*>(0x414B4C), &SetSeed))
        LOG_ERROR("[OverrideManager] Unable to patch srand() call");

    std::vector<void*> randAddresses =
    {
        reinterpret_cast<void*>(0x40DC20), reinterpret_cast<void*>(0x40DC31), reinterpret_cast<void*>(0x40E036), reinterpret_cast<void*>(0x40E8C7),
        reinterpret_cast<void*>(0x4114BA), reinterpret_cast<void*>(0x411545), reinterpret_cast<void*>(0x4115A1), reinterpret_cast<void*>(0x411628),
        reinterpret_cast<void*>(0x411650), reinterpret_cast<void*>(0x41167C), reinterpret_cast<void*>(0x413BA9), reinterpret_cast<void*>(0x416867),
        reinterpret_cast<void*>(0x4168CF), reinterpret_cast<void*>(0x4168D9), reinterpret_cast<void*>(0x4168E3), reinterpret_cast<void*>(0x416965),
        reinterpret_cast<void*>(0x41696F), reinterpret_cast<void*>(0x416979), reinterpret_cast<void*>(0x419C68), reinterpret_cast<void*>(0x419C8D),
        reinterpret_cast<void*>(0x41A43E), reinterpret_cast<void*>(0x41A465), reinterpret_cast<void*>(0x41A47A), reinterpret_cast<void*>(0x41B7D3),
        reinterpret_cast<void*>(0x41B7FD), reinterpret_cast<void*>(0x41BA93), reinterpret_cast<void*>(0x424FCF), reinterpret_cast<void*>(0x42500D),
        reinterpret_cast<void*>(0x42539F), reinterpret_cast<void*>(0x426C2B), reinterpret_cast<void*>(0x427098), reinterpret_cast<void*>(0x4270FE),
        reinterpret_cast<void*>(0x427C36), reinterpret_cast<void*>(0x427CD4), reinterpret_cast<void*>(0x42A7AB), reinterpret_cast<void*>(0x42B26F),
        reinterpret_cast<void*>(0x42DC6D), reinterpret_cast<void*>(0x43177F), reinterpret_cast<void*>(0x432083), reinterpret_cast<void*>(0x4320DA),

        reinterpret_cast<void*>(0x432155), reinterpret_cast<void*>(0x432F4D), reinterpret_cast<void*>(0x433E58), reinterpret_cast<void*>(0x434B77),
        reinterpret_cast<void*>(0x435C52), reinterpret_cast<void*>(0x439C46), reinterpret_cast<void*>(0x43AAA4), reinterpret_cast<void*>(0x43AABA),
        reinterpret_cast<void*>(0x43D5F4), reinterpret_cast<void*>(0x43E336), reinterpret_cast<void*>(0x43E360), reinterpret_cast<void*>(0x43E497),
        reinterpret_cast<void*>(0x443011), reinterpret_cast<void*>(0x4483A5), reinterpret_cast<void*>(0x44ADCB), reinterpret_cast<void*>(0x44DA13),
        reinterpret_cast<void*>(0x451F26), reinterpret_cast<void*>(0x45205B), reinterpret_cast<void*>(0x4520AB), reinterpret_cast<void*>(0x45220B),
        reinterpret_cast<void*>(0x45222C), reinterpret_cast<void*>(0x4524E7), reinterpret_cast<void*>(0x4524F6), reinterpret_cast<void*>(0x452612),
        reinterpret_cast<void*>(0x45437D), reinterpret_cast<void*>(0x454388), reinterpret_cast<void*>(0x464BD1), reinterpret_cast<void*>(0x46EFB1),
        reinterpret_cast<void*>(0x46EFF1), reinterpret_cast<void*>(0x46F02A), reinterpret_cast<void*>(0x46F050), reinterpret_cast<void*>(0x46F0F8),
        reinterpret_cast<void*>(0x46F633), reinterpret_cast<void*>(0x46F656), reinterpret_cast<void*>(0x46F6D9), reinterpret_cast<void*>(0x46F892),
        reinterpret_cast<void*>(0x46F935), reinterpret_cast<void*>(0x46F958), reinterpret_cast<void*>(0x46FB85), reinterpret_cast<void*>(0x46FB9F),

        reinterpret_cast<void*>(0x4734C5), reinterpret_cast<void*>(0x4781AB), reinterpret_cast<void*>(0x47828A), reinterpret_cast<void*>(0x47BE76),
        reinterpret_cast<void*>(0x47BE8C), reinterpret_cast<void*>(0x47BEA8), reinterpret_cast<void*>(0x47BEC4), reinterpret_cast<void*>(0x47D755),
        reinterpret_cast<void*>(0x47DE0B), reinterpret_cast<void*>(0x47DE78), reinterpret_cast<void*>(0x47DEDF), reinterpret_cast<void*>(0x47E0E4),
        reinterpret_cast<void*>(0x47E5E2), reinterpret_cast<void*>(0x47E845), reinterpret_cast<void*>(0x47E8F0), reinterpret_cast<void*>(0x47EE21),
        reinterpret_cast<void*>(0x485279), reinterpret_cast<void*>(0x4852B0), reinterpret_cast<void*>(0x485C50), reinterpret_cast<void*>(0x48F951),
        reinterpret_cast<void*>(0x48F980), reinterpret_cast<void*>(0x49AD8A), reinterpret_cast<void*>(0x49ADBE), reinterpret_cast<void*>(0x4A18DE),
        reinterpret_cast<void*>(0x4A3E95), reinterpret_cast<void*>(0x4A4797), reinterpret_cast<void*>(0x4A47BA), reinterpret_cast<void*>(0x4A6D23),
        reinterpret_cast<void*>(0x4A7AE8), reinterpret_cast<void*>(0x4ABB88), reinterpret_cast<void*>(0x4ABBDD), reinterpret_cast<void*>(0x4AC0D7),
        reinterpret_cast<void*>(0x4B94A2), reinterpret_cast<void*>(0x4B94B3), reinterpret_cast<void*>(0x4B9FE2), reinterpret_cast<void*>(0x4BAA8A),
        reinterpret_cast<void*>(0x4BC6C3), reinterpret_cast<void*>(0x4BC6DF), reinterpret_cast<void*>(0x4BC6FB), reinterpret_cast<void*>(0x4BCF1A),

        reinterpret_cast<void*>(0x4BD0C4), reinterpret_cast<void*>(0x4DB1EC), reinterpret_cast<void*>(0x4DB29C), reinterpret_cast<void*>(0x4DB2B7),
        reinterpret_cast<void*>(0x4E242A), reinterpret_cast<void*>(0x4E25E0), reinterpret_cast<void*>(0x4E2606), reinterpret_cast<void*>(0x4E37A8),
        reinterpret_cast<void*>(0x4E37CF), reinterpret_cast<void*>(0x4E3948), reinterpret_cast<void*>(0x5145F3), reinterpret_cast<void*>(0x521DBF),
        reinterpret_cast<void*>(0x52B801), reinterpret_cast<void*>(0x55BE28), reinterpret_cast<void*>(0x578680), reinterpret_cast<void*>(0x582B54),
        reinterpret_cast<void*>(0x582B5E), reinterpret_cast<void*>(0x582DC3), reinterpret_cast<void*>(0x582DCD), reinterpret_cast<void*>(0x5839DD),
        reinterpret_cast<void*>(0x5839E7), reinterpret_cast<void*>(0x583C34), reinterpret_cast<void*>(0x583C3E), reinterpret_cast<void*>(0x5A726C),
        reinterpret_cast<void*>(0x5A8270), reinterpret_cast<void*>(0x5A95B5), reinterpret_cast<void*>(0x5A95E6), 
        reinterpret_cast<void*>(0x5AE40E), reinterpret_cast<void*>(0x5AE847), reinterpret_cast<void*>(0x5B7978), reinterpret_cast<void*>(0x5B79F8),
        reinterpret_cast<void*>(0x5C4FE7), reinterpret_cast<void*>(0x5C7C40), reinterpret_cast<void*>(0x5C7C7A), reinterpret_cast<void*>(0x5C7CA1),
        reinterpret_cast<void*>(0x5F1AC3), reinterpret_cast<void*>(0x5F1AE5), reinterpret_cast<void*>(0x5F1B9B), reinterpret_cast<void*>(0x5F1BBD)
    };

    if (!Util::OverwriteCallAtAddressFromVector(randAddresses, &Random))
        LOG_ERROR("[OverrideManager] Unable to patch rand() calls");

    // Aleist3r: this is retarded workaround; there is one case where seed
    // needs to be positive part of int16_t, otherwise game crashes
    if (!Util::OverwriteCallAtAddress(reinterpret_cast<void*>(0x5A9617), &RandomLow))
        LOG_ERROR("[OverrideManager] Unable to patch rand() calls");
}

void OverrideManager::Initialize()
{
    LOG_INFO("[OverrideManager] Initializing...");

    if (sDLLCfg->ShouldUseCustomPRNG())
        PatchRNG();

    if (!InitializeFilesystem())
        return;

    if (LoadStringTableIndex())
        LoadStringResources();

    LoadPeasantNamesResources();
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
            LOG_ERROR("[OverrideManager] LoadStringResources error: file \"%s\" does not exist.", path.c_str());

            return;
        }

        if (!file.is_open())
        {
            LOG_ERROR("[OverrideManager] LoadStringResources error: unable to open file: \"%s\"", path.c_str());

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
                LOG_WARN("[OverrideManager] LoadStringResources: key \"%i\" in file \"%s\" is out of range, valid values are between 0 - %i. Skipping line.", parsedLine.first, path.c_str(), INT32_MAX);

                continue;
            }

            if (stringMap.find(parsedLine.first) != stringMap.end())
            {
                LOG_WARN("[OverrideManager] LoadStringResources: duplicate key \"%i\" in string map. Skipping line.", parsedLine.first);

                continue;
            }

            stringMap.emplace(std::move(parsedLine));
        }

        if (!stringMap.empty())
            m_stringMap.emplace(std::make_pair(key, stringMap));
    }
}

void OverrideManager::LoadPeasantNamesResources()
{
    std::string path1("Override/PeasantNames.toml");
    std::string path2("Override/PeasantSurnames.toml");
    std::filesystem::path filepath1(path1);
    std::filesystem::path filepath2(path2);

    if (std::filesystem::exists(filepath1))
    {
        std::ifstream file(filepath1);
        std::string line;

        if (!file.is_open())
        {
            LOG_ERROR("[OverrideManager] LoadPeasantNamesResources error: unable to open file: \"%s\"", path1.c_str());

            return;
        }

        while (std::getline(file, line))
        {
            LOG_DEBUG("[OverrideManager] LoadPeasantNamesResources, line: %s", line.c_str());

            std::string parsedLine = TOML::ParseLineSimple(line);

            if (!parsedLine.empty())
                m_peasantFirstNames.emplace_back(parsedLine);
        }

        LOG_INFO("[OverrideManager] LoadPeasantNamesResources: loaded %u names.", m_peasantFirstNames.size());
    }

    if (std::filesystem::exists(filepath2))
    {
        std::ifstream file(filepath2);
        std::string line;

        if (!file.is_open())
        {
            LOG_ERROR("[OverrideManager] LoadPeasantNamesResources error: unable to open file: \"%s\"", path2.c_str());

            return;
        }

        while (std::getline(file, line))
        {
            LOG_DEBUG("[OverrideManager] LoadPeasantNamesResources, line: %s", line.c_str());

            std::string parsedLine = TOML::ParseLineSimple(line);

            if (!parsedLine.empty())
                m_peasantSurnames.emplace_back(parsedLine);
        }

        LOG_INFO("[OverrideManager] LoadPeasantNamesResources: loaded %u surnames.", m_peasantSurnames.size());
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

bool OverrideManager::GetPeasantFirstName(WString* wstring)
{
    if (m_peasantFirstNames.empty())
        return false;

    size_t pos = Random() % m_peasantFirstNames.size();
    auto& temp = m_peasantFirstNames[pos];

    if (!temp.size())
        return false;

    LOG_DEBUG("[OverrideManager] GetPeasantFirstName, pos: %u, first name: %s", pos, temp.c_str());

    wstring->Validate();

    uint32_t stringArray[4] = { 0 };
    WString* stringPtr = reinterpret_cast<WString*>(stringArray);

    WString::Assign(wstring, temp.c_str(), true);

    return true;
}

bool OverrideManager::GetPeasantSurname(WString* wstring)
{
    if (m_peasantSurnames.empty())
        return false;

    size_t pos = Random() % m_peasantSurnames.size();
    auto& temp = m_peasantSurnames[pos];

    if (!temp.size())
        return false;

    LOG_DEBUG("[OverrideManager] GetPeasantSurname, pos: %u, surname: %s", pos, temp.c_str());

    WString::Assign(wstring, temp.c_str(), true);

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
