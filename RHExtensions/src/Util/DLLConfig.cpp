#include <Data/Adresses.hpp>
#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/String.hpp>
#include <Util/TOML.hpp>

#include <filesystem>
#include <fstream>

DLLConfig::DLLConfig()
{
    LoadConfig();
}

DLLConfig* DLLConfig::GetInstance()
{
    static DLLConfig instance;

    return &instance;
}

void DLLConfig::LoadConfig()
{
    std::string path("DLLConfig.toml");
    std::filesystem::path filepath(path);

    if (!std::filesystem::exists(filepath))
    {
        LOG_INFO("[DLLConfig] \"%s\" does not exist.", path.c_str());

        return;
    }

    std::ifstream file(filepath);

    if (!file.is_open())
    {
        LOG_ERROR("[DLLConfig] Unable to open file: \"%s\"", path.c_str());

        return;
    }

    std::string line;
    uint32_t count = 0;

    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '[' || line[0] == '#')
            continue;

        std::pair<std::string, std::string> parsedLine = TOML::ParseLineWithStringKey(line);

        LOG_DEBUG("[DLLConfig] LoadStringResources pair, first: %s, pair second: %s", parsedLine.first.c_str(), parsedLine.second.c_str());

        if(ParseConfigLine(parsedLine))
            count++;
    }

    if (count)
        m_isDataLoaded = true;
}

bool DLLConfig::ParseConfigLine(const std::pair<std::string, std::string>& parsedLine)
{
    LOG_DEBUG("[DLLConfig] ParseConfigLine called");

    bool result = false;

    if (parsedLine.first == "CustomCmdLineParser")
    {
        if (parsedLine.second == "true")
            m_cmdLineParser = true;
        else if (parsedLine.second == "false")
            m_cmdLineParser = false;

        result = true;
    }

    if (parsedLine.first == "OverrideManager")
    {
        if (parsedLine.second == "true")
            m_overrideMgr = true;
        else if (parsedLine.second == "false")
            m_overrideMgr = false;

        result = true;
    }

    if (parsedLine.first == "CustomPeasantNames")
    {
        if (parsedLine.second == "true")
            m_customPeasantNames = true;
        else if (parsedLine.second == "false")
            m_customPeasantNames = false;

        result = true;
    }

    if (parsedLine.first == "Wall512PRNG")
    {
        if (parsedLine.second == "true")
            m_customPRNG = true;
        else if (parsedLine.second == "false")
            m_customPRNG = false;

        result = true;
    }

    if (parsedLine.first == "AdjustedPortraitText")
    {
        if (parsedLine.second == "true")
            m_adjustedPortraitText = true;
        else if (parsedLine.second == "false")
            m_adjustedPortraitText = false;

        result = true;
    }

    if (parsedLine.first == "LaunchedVersion")
    {
        if (parsedLine.second == "Demo" || parsedLine.second == "Demo2")
        {
            m_demoType = parsedLine.second;
            m_isDemo = true;
        }

        result = true;
    }

    if (parsedLine.first == "ForcedDifficultyLevel")
    {
        if (parsedLine.second == "Easy")
            m_forcedDifficultyLevel = 1;
        else if (parsedLine.second == "Medium")
            m_forcedDifficultyLevel = 2;
        else if (parsedLine.second == "Hard")
            m_forcedDifficultyLevel = 3;
        else if (parsedLine.second == "None" || parsedLine.second == "")
            m_forcedDifficultyLevel = 0;

        result = true;
    }

    if (parsedLine.first == "Console")
    {
        if (parsedLine.second == "true")
            m_console = true;
        else if (parsedLine.second == "false")
            m_console = false;

        result = true;
    }

    if (parsedLine.first == "Fullscreen")
    {
        if (parsedLine.second == "true")
            m_fullscreenMode = true;
        else if (parsedLine.second == "false")
            m_fullscreenMode = false;

        result = true;
    }

    if (parsedLine.first == "Sound")
    {
        if (parsedLine.second == "true")
            m_sound = true;
        else if (parsedLine.second == "false")
            m_sound = false;

        result = true;
    }

    if (parsedLine.first == "CheckSoundData")
    {
        if (parsedLine.second == "true")
            m_checkSoundData = true;
        else if (parsedLine.second == "false")
            m_checkSoundData = false;

        result = true;
    }

    if (parsedLine.first == "Highlander")
    {
        if (parsedLine.second == "true")
            m_highlander = true;
        else if (parsedLine.second == "false")
            m_highlander = false;

        result = true;
    }

    if (parsedLine.first == "Highlander2")
    {
        if (parsedLine.second == "true")
            m_highlander2 = true;
        else if (parsedLine.second == "false")
            m_highlander2 = false;

        result = true;
    }

    if (parsedLine.first == "Whatsup")
    {
        if (parsedLine.second == "true")
            m_whatsup = true;
        else if (parsedLine.second == "false")
            m_whatsup = false;

        result = true;
    }

    if (parsedLine.first == "Ezekiel2517")
    {
        if (parsedLine.second == "true")
            m_ezekiel2517 = true;
        else if (parsedLine.second == "false")
            m_ezekiel2517 = false;

        result = true;
    }

    if (parsedLine.first == "Noise")
    {
        if (parsedLine.second == "true")
            m_noise = true;
        else if (parsedLine.second == "false")
            m_noise = false;

        result = true;
    }

    if (parsedLine.first == "GoldenEye")
    {
        if (parsedLine.second == "true")
            m_goldenEye = true;
        else if (parsedLine.second == "false")
            m_goldenEye = false;

        result = true;
    }

    if (parsedLine.first == "Script")
    {
        if (parsedLine.second == "true")
            m_script = true;
        else if (parsedLine.second == "false")
            m_script = false;

        result = true;
    }

    if (parsedLine.first == "SoftwareMouse")
    {
        if (parsedLine.second == "true")
            m_softwareMouse = true;
        else if (parsedLine.second == "false")
            m_softwareMouse = false;

        result = true;
    }

    if (parsedLine.first == "RecordCacheActivity")
    {
        if (parsedLine.second == "true")
            m_recordCacheActivity = true;
        else if (parsedLine.second == "false")
            m_recordCacheActivity = false;

        result = true;
    }

    if (parsedLine.first == "IgnoreDefaultLoose")
    {
        if (parsedLine.second == "true")
            m_ignoreDefaultLoose = true;
        else if (parsedLine.second == "false")
            m_ignoreDefaultLoose = false;

        result = true;
    }

    if (parsedLine.first == "Gamepad")
    {
        if (parsedLine.second == "true")
            m_gamepad = true;
        else if (parsedLine.second == "false")
            m_gamepad = false;

        result = true;
    }

    if (parsedLine.first == "BypassFogSpriteCrash")
    {
        if (parsedLine.second == "true")
            m_bypassFogSpriteCrash = true;
        else if (parsedLine.second == "false")
            m_bypassFogSpriteCrash = false;

        result = true;
    }

    if (parsedLine.first == "ProtoLevelFilename")
    {
        if (!m_isDemo)
        {
            if (parsedLine.second != "None" || parsedLine.second != "")
                m_protoLevelFilename = parsedLine.second;
        }
        else
        {
            LOG_DEBUG("[DLLConfig] ParseConfigLine demo type: %s", m_demoType.c_str());

            if (m_demoType == "Demo")
                m_protoLevelFilename = "Leicester";
            else if (m_demoType == "Demo2")
                m_protoLevelFilename = "Lincoln";
            else
                m_isDemo = false;
        }

        result = true;
    }

    if (parsedLine.first == "MissionFilename")
    {
        if (!m_isDemo)
        {
            if (parsedLine.second != "None" || parsedLine.second != "")
                m_misionFilename = parsedLine.second;
        }
        else
        {
            LOG_DEBUG("[DLLConfig] ParseConfigLine demo type: %s", m_demoType.c_str());

            if (m_demoType == "Demo")
                m_misionFilename = "S02_Lei_MP";
            else if (m_demoType == "Demo2")
                m_misionFilename = "Str01_Lin_EC";
            else
                m_isDemo = false;
        }

        result = true;
    }

    if (parsedLine.first == "Party")
    {
        if (!m_isDemo)
        {
            if (parsedLine.second != "None" || parsedLine.second != "")
                m_pcs = parsedLine.second;
        }
        else
        {
            LOG_DEBUG("[DLLConfig] ParseConfigLine demo type: %s", m_demoType.c_str());

            if (m_demoType == "Demo")
                m_pcs = "RJMT";
            else if (m_demoType == "Demo2")
                m_pcs = "RSABC";
            else
                m_isDemo = false;
        }

        result = true;
    }

    return result;
}

bool DLLConfig::IsDataLoaded() const
{
    return m_isDataLoaded;
}

bool DLLConfig::ShouldUseAdjustedPortraitText() const
{
    return m_adjustedPortraitText;
}

bool DLLConfig::ShouldUseCustomCommandLineParser() const
{
    return m_cmdLineParser;
}

bool DLLConfig::ShouldUseCustomPeasantNames() const
{
    return m_customPeasantNames;
}

bool DLLConfig::ShouldUseCustomPRNG() const
{
    return m_customPRNG;
}

bool DLLConfig::ShouldUseOverrideManager() const
{
    return m_overrideMgr;
}
