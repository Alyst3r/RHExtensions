#include <Util/Logger.hpp>
#include <Util/TOML.hpp>

#include <stdexcept>

std::string TOML::ParseLineSimple(std::string& line)
{
    std::string result = StripComment(line);
    
    result = StripQuotes(result);

    result.erase(std::remove_if(result.begin(), result.end(), [](unsigned char c) { return !(c >= 0x80 || std::isalpha(c)); }), result.end());

    return result;
}

std::pair<long_t, std::string> TOML::ParseLineWithIntKey(std::string& line)
{
    long_t first = ExtractAndTrimIntKey(line);
    std::string second = StripComment(line);
    second = StripQuotes(second);

    LOG_DEBUG("[TOML] ParseLineWithIntKey pair, first: %i, second: %s", first, second.c_str());

    return std::make_pair(first, second);
}

std::pair<std::string, std::string> TOML::ParseLineWithStringKey(std::string& line)
{
    std::string first = ExtractAndTrimStringKey(line);
    std::string second = StripComment(line);
    second = StripQuotes(second);

    LOG_DEBUG("[TOML] ParseLineWithStringKey pair, first: %s, second: %s", first.c_str(), second.c_str());

    return std::make_pair(first, second);
}

long_t TOML::ExtractAndTrimIntKey(std::string& line)
{
    long_t key = -1;
    std::string stringKey = ExtractKey(line);

    try
    {
        key = std::stoi(stringKey);
    }
    catch (std::invalid_argument const& e)
    {
        LOG_ERROR("[TOML] ExtractAndTrimIntKey invalid argument exception: \"%s\"", e.what());
    }
    catch (std::out_of_range const& e)
    {
        LOG_ERROR("[TOML] ExtractAndTrimIntKey out of range exception: \"%s\"", e.what());
    }

    TrimLine(line);

    return key;
}

std::string TOML::ExtractAndTrimStringKey(std::string& line)
{
    std::string key = ExtractKey(line);

    TrimLine(line);

    return key;
}

std::string TOML::ExtractKey(const std::string& line)
{
    return line.substr(0, line.find_first_of(" "));
}

std::string TOML::StripComment(const std::string& line)
{
    std::string result = line;
    size_t end = result.find_first_of("#");

    if (end != std::string::npos)
        result.erase(end);

    return result;
}

std::string TOML::StripQuotes(const std::string& line)
{
    std::string result = line;
    size_t end = result.find_last_not_of(" \t\r\n");

    if (end != std::string::npos)
        result.erase(end + 1);

    if (result.size() >= 2 && result.front() == '"' && result.back() == '"')
        return result.substr(1, result.size() - 2);

    return result;
}

void TOML::TrimLine(std::string& line)
{
    line = line.substr(line.find_first_of("\""));
}
