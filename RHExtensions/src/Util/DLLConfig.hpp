#pragma once

#include <SharedDefines.hpp>

#include <cstdint>
#include <string>

class DLLConfig
{
public:
    static DLLConfig* GetInstance();

    bool IsDataLoaded() const;
    bool ShouldUseAdjustedPortraitText() const;
    bool ShouldUseCustomCommandLineParser() const;
    bool ShouldUseCustomPeasantNames() const;
    bool ShouldUseCustomPRNG() const;
    bool ShouldUseOverrideManager() const;

private:
    bool m_isDataLoaded = false;
    bool m_cmdLineParser = false;
    bool m_overrideMgr = false;
    bool m_customPeasantNames = false;
    bool m_customPRNG = false;
    bool m_adjustedPortraitText = false;

    // RHGlobalOptions
    uint16_t m_forcedDifficultyLevel = 0;
    bool m_console = true;
    bool m_fullscreenMode = true;
    bool m_sound = true;
    bool m_checkSoundData = false;  
    bool m_highlander = false;
    bool m_highlander2 = false;
    bool m_whatsup = false;
    bool m_ezekiel2517 = false;
    bool m_noise = false;
    bool m_goldenEye = false;
    bool m_script = true;
    bool m_softwareMouse = false;
    bool m_recordCacheActivity = false;
    bool m_ignoreDefaultLoose = false;
    bool m_gamepad = false;
    bool m_bypassFogSpriteCrash = false;

    bool m_isDemo = false;

    std::string m_demoType;
    std::string m_protoLevelFilename;
    std::string m_misionFilename;
    std::string m_pcs;

    DLLConfig();
    DLLConfig(const DLLConfig&) = delete;
    DLLConfig(DLLConfig&&) = delete;
    ~DLLConfig() = default;

    void LoadConfig();

    bool ParseConfigLine(const std::pair<std::string, std::string>& parsedLine);

    DLLConfig& operator=(const DLLConfig&) = delete;
    DLLConfig& operator=(DLLConfig&&) = delete;

    friend class CmdLineParser;
};

#define sDLLCfg DLLConfig::GetInstance()
