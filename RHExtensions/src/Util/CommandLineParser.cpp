#include <Data/Adresses.hpp>
#include <Util/CommandLineParser.hpp>
#include <Util/DLLConfig.hpp>
#include <Util/Logger.hpp>
#include <Util/String.hpp>
#include <Util/Toolbox.hpp>

#include <algorithm>

CmdLineParser* CmdLineParser::GetInstance()
{
    static CmdLineParser instance;

    return &instance;
}

void CmdLineParser::EvaluateArguments()
{
    LOG_DEBUG("[CmdLineParser] EvaluateArguments called");

    if (sDLLCfg->IsDataLoaded())
        EvaluateDLLConfig();

    if (sCmdLineParser->HasArgument(std::string("-checksounddata")))
        gGlobalOptions->m_checkSoundData = true;

    if (sCmdLineParser->HasArgument(std::string("-difficulty")))
        gGlobalOptions->m_forcedDifficultyLevel = sCmdLineParser->GetValueForDifficulty();

    if (sCmdLineParser->HasArgument(std::string("-extracthunk")))
    {
        Toolbox::ExtractHunk();

        gGlobalOptions->m_setReg = true;
    }

    if (sCmdLineParser->HasArgument(std::string("-fullscreen")))
        gGlobalOptions->m_fullscreenMode = true;

    if (sCmdLineParser->HasArgument(std::string("-gamepad")))
        gGlobalOptions->m_gamepad = true;

    if (sCmdLineParser->HasArgument(std::string("-goldeneye")))
        gGlobalOptions->m_goldenEye = true;

    if (sCmdLineParser->HasArgument(std::string("-highlander")))
        gGlobalOptions->m_highlander = true;

    if (sCmdLineParser->HasArgument(std::string("-highlander2")))
        gGlobalOptions->m_highlander2 = true;

    if (sCmdLineParser->HasArgument(std::string("-logcache")))
        gGlobalOptions->m_recordCacheActivity = true;

    if (sCmdLineParser->HasArgument(std::string("-nodefaultloose")))
        gGlobalOptions->m_ignoreDefaultLoose = true;

    if (sCmdLineParser->HasArgument(std::string("-nofog")))
        gGlobalOptions->m_bypassFogSpriteCrash = true;

    if (sCmdLineParser->HasArgument(std::string("-nofullscreen")))
        gGlobalOptions->m_fullscreenMode = false;

    if (sCmdLineParser->HasArgument(std::string("-noise")))
        gGlobalOptions->m_noise = true;

    if (sCmdLineParser->HasArgument(std::string("-noscript")))
        gGlobalOptions->m_script = false;

    if (sCmdLineParser->HasArgument(std::string("-nosound")))
        gGlobalOptions->m_sound = false;

    if (sCmdLineParser->HasArgument(std::string("-softwaremouse")))
        gGlobalOptions->m_softwareMouse = true;

    if (sCmdLineParser->HasArgument(std::string("-whatsup")))
        gGlobalOptions->m_whatsup = true;
}

void CmdLineParser::FillArguments()
{
    LOG_INFO("[CmdLineParser] Filling command line arguments");

    int32_t argc = 0;
    LPWSTR* argvW = CommandLineToArgvW(GetCommandLineW(), &argc);

    m_cmdLineArgs.clear();

    if (!argvW)
    {
        LOG_ERROR("[CmdLineParser] CommandLineToArgvW failed");

        return;
    }

    for (int32_t i = 1; i < argc; i++)
    {
        std::string temp = WideToUtf8(argvW[i]);

        LOG_DEBUG("[CmdLineParser] Parsing command line arguments, argument %i, \"%s\"", i, temp.c_str());

        Normalize(temp);
        m_cmdLineArgs.emplace_back(temp);
    }

    LocalFree(argvW);
}

int32_t CmdLineParser::GetValueForArgument(const std::string& argument) const
{
    LOG_DEBUG("[CmdLineParser] GetValueForArgument, argument: %s", argument.c_str());

    for (size_t i = 0; i < m_cmdLineArgs.size() && i + 1 < m_cmdLineArgs.size(); i++)
        if (m_cmdLineArgs[i] == argument)
        {
            int32_t temp = 0;

            try
            {
                temp = std::stoi(m_cmdLineArgs[i + 1]);
            }
            catch (std::invalid_argument const& e)
            {
                LOG_ERROR("[CmdLineParser] GetValueForArgument: invalid argument \"%s\"", e.what());

                temp = 0xCCCCCCCC;
            }
            catch (std::out_of_range const& e)
            {
                LOG_ERROR("[CmdLineParser] GetValueForArgument: out of range exception \"%s\"", e.what());

                temp = 0xCCCCCCCC;
            }

            return temp;
        }

    return 0xCCCCCCCC;
}

uint16_t CmdLineParser::GetValueForDifficulty() const
{
    LOG_DEBUG("[CmdLineParser] GetValueForDifficulty called");

    for (size_t i = 0; i < m_cmdLineArgs.size() && i + 1 < m_cmdLineArgs.size(); i++)
        if (m_cmdLineArgs[i] == std::string("-difficulty"))
        {
            if (m_cmdLineArgs[i + 1] == "easy")
                return 1;
            else if (m_cmdLineArgs[i + 1] == "medium")
                return 2;
            if (m_cmdLineArgs[i + 1] == "hard")
                return 3;
        }

    return 0;
}

bool CmdLineParser::HasArgument(const std::string& argument) const
{
    LOG_DEBUG("[CmdLineParser] HasArgument called, argument: %s", argument.c_str());

    for (size_t i = 0; i < m_cmdLineArgs.size(); i++)
        if (m_cmdLineArgs[i] == argument)
            return true;

    return false;
}

void CmdLineParser::EvaluateDLLConfig()
{
    LOG_DEBUG("[CmdLineParser] EvaluateDLLConfig called");

    DLLConfig* instance = DLLConfig::GetInstance();

    if (instance->m_forcedDifficultyLevel != gGlobalOptions->m_forcedDifficultyLevel)
        gGlobalOptions->m_forcedDifficultyLevel = instance->m_forcedDifficultyLevel;

    if (instance->m_console != gGlobalOptions->m_console)
        gGlobalOptions->m_console = instance->m_console;

    if (instance->m_fullscreenMode != gGlobalOptions->m_fullscreenMode)
        gGlobalOptions->m_fullscreenMode = instance->m_fullscreenMode;

    if (instance->m_sound != gGlobalOptions->m_sound)
        gGlobalOptions->m_sound = instance->m_sound;

    if (instance->m_checkSoundData != gGlobalOptions->m_checkSoundData)
        gGlobalOptions->m_checkSoundData = instance->m_checkSoundData;

    if (instance->m_highlander != gGlobalOptions->m_highlander)
        gGlobalOptions->m_highlander = instance->m_highlander;

    if (instance->m_highlander2 != gGlobalOptions->m_highlander2)
        gGlobalOptions->m_highlander2 = instance->m_highlander2;

    if (instance->m_whatsup != gGlobalOptions->m_whatsup)
        gGlobalOptions->m_whatsup = instance->m_whatsup;

    if (instance->m_ezekiel2517 != gGlobalOptions->m_ezekiel2517)
        gGlobalOptions->m_ezekiel2517 = instance->m_ezekiel2517;

    if (instance->m_noise != gGlobalOptions->m_noise)
        gGlobalOptions->m_noise = instance->m_noise;

    if (instance->m_goldenEye != gGlobalOptions->m_goldenEye)
        gGlobalOptions->m_goldenEye = instance->m_goldenEye;

    if (instance->m_script != gGlobalOptions->m_script)
        gGlobalOptions->m_script = instance->m_script;

    if (instance->m_softwareMouse != gGlobalOptions->m_softwareMouse)
        gGlobalOptions->m_softwareMouse = instance->m_softwareMouse;

    if (instance->m_recordCacheActivity != gGlobalOptions->m_recordCacheActivity)
        gGlobalOptions->m_recordCacheActivity = instance->m_recordCacheActivity;

    if (instance->m_ignoreDefaultLoose != gGlobalOptions->m_ignoreDefaultLoose)
        gGlobalOptions->m_ignoreDefaultLoose = instance->m_ignoreDefaultLoose;

    if (instance->m_gamepad != gGlobalOptions->m_gamepad)
        gGlobalOptions->m_gamepad = instance->m_gamepad;

    if (instance->m_bypassFogSpriteCrash != gGlobalOptions->m_bypassFogSpriteCrash)
        gGlobalOptions->m_bypassFogSpriteCrash = instance->m_bypassFogSpriteCrash;

    if (!instance->m_protoLevelFilename.empty() && instance->m_protoLevelFilename != "None")
        String::Assign(&gGlobalOptions->m_protoLevelFilename, instance->m_protoLevelFilename.c_str());
    
    if (!instance->m_misionFilename.empty() && instance->m_misionFilename != "None")
        String::Assign(&gGlobalOptions->m_misionFilename, instance->m_misionFilename.c_str());

    if (!instance->m_pcs.empty() && instance->m_pcs != "None")
        String::Assign(&gGlobalOptions->m_pcs, instance->m_pcs.c_str());
}

void CmdLineParser::Normalize(std::string& arg)
{
    LOG_DEBUG("[CmdLineParser] Normalize called");

    std::transform(arg.begin(), arg.end(), arg.begin(), [](uint8_t c) { return std::tolower(c); });
}

std::string CmdLineParser::WideToUtf8(const std::wstring& wstr)
{
    if (wstr.empty())
        return {};

    int32_t size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string result(size - 1, '\0');

    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, result.data(), size, nullptr, nullptr);

    return result;
}

