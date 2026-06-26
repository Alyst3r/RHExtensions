#pragma once

#include <SharedDefines.hpp>

#include <Windows.h>
#include <string>
#include <vector>

class CmdLineParser
{
public:
    static CmdLineParser* GetInstance();

    static void EvaluateArguments();

    void FillArguments();

    int32_t GetValueForArgument(const std::string& argument) const;
    uint16_t GetValueForDifficulty() const;
    bool HasArgument(const std::string& argument) const;

private:
    std::vector<std::string> m_cmdLineArgs;

    CmdLineParser() = default;
    CmdLineParser(const CmdLineParser&) = delete;
    CmdLineParser(CmdLineParser&&) = delete;
    ~CmdLineParser() = default;

    static void EvaluateDLLConfig();

    void Normalize(std::string& arg);
    std::string CmdLineParser::WideToUtf8(const std::wstring& wstr);

    CmdLineParser& operator=(const CmdLineParser&) = delete;
    CmdLineParser& operator=(CmdLineParser&&) = delete;
};

#define sCmdLineParser CmdLineParser::GetInstance()
