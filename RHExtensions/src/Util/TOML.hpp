#pragma once

#include <SharedDefines.hpp>

#include <string>
#include <utility>

class TOML
{
public:
    static std::string ParseLineSimple(std::string& line);
    static std::pair<long_t, std::string> ParseLineWithIntKey(std::string& line);
    static std::pair<std::string, std::string> ParseLineWithStringKey(std::string& line);

private:
    TOML() = delete;
    TOML(const TOML&) = delete;
    TOML(TOML&&) = delete;
    ~TOML() = delete;

    static long_t ExtractAndTrimIntKey(std::string& line);
    static std::string ExtractAndTrimStringKey(std::string& line);
    static std::string ExtractKey(const std::string& line);
    static std::string StripComment(const std::string& line);
    static std::string StripQuotes(const std::string& line);
    static void TrimLine(std::string& line);

    TOML& operator=(const TOML&) = delete;
    TOML& operator=(TOML&&) = delete;
};
