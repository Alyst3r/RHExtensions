#pragma once

#include <Util/String.hpp>

struct RHGlobalOptions
{
    uint16_t m_majorVersion;
    uint16_t m_version;
    uint16_t m_buildNumber;
    uint16_t m_skip;
    uint16_t m_divide;
    uint16_t m_returnVersion;

    String m_releaseName;
    String m_unreferenced0; //m_oldLevelFileName
    String m_protoLevelFilename;
    String m_misionFilename;
    String m_pcs;

    uint16_t m_forcedDifficultyLevel;

    String m_saveDirectory;
    String m_levelDirectory;
    String m_soundDirectory;
    String m_musicDirectory;
    String m_characterDirectory;
    String m_animationDirectory;
    String m_configurationDirectory;
    String m_interfaceDirectory;
    String m_textDirectory;
    String m_cinematicsDirectory;

    bool m_quit;
    bool m_console;
    bool m_recordMovie;
    bool m_filterMovie;
    bool m_fullscreenMode;
    bool m_sound;
    bool m_checkSoundData;
    bool m_unreferenced1; //m_patchCharacters;
    bool m_unreferenced2; //m_ricky;
    bool m_highlander;
    bool m_highlander2;
    bool m_whatsup;
    bool m_unused0;
    bool m_ezekiel2517;
    bool m_unreferenced3; //m_nuke;
    bool m_noise;
    bool m_goldenEye;
    bool m_script;
    bool m_softwareMouse;
    bool m_unreferenced4; //m_load;
    bool m_recordCacheActivity;
    bool m_ignoreDefaultLoose;
    bool m_unreferenced5; //m_generateSkipData;
    bool m_setReg;
    bool m_unreferenced6; //m_simulateUser;
    bool m_recordScreenshots;
    bool m_gamepad;
    bool m_bypassFogSpriteCrash;
    bool m_recordDefaultKeyConfig;

    int16_t m_unreferenced7; //m_soundDeviceID;

    ~RHGlobalOptions() = delete;
};
