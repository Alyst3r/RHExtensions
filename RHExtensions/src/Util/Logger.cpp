#include <Util/Logger.hpp>

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <iomanip>
#include <sstream>

Logger::Logger()
{
    if (!std::filesystem::exists("Logs"))
        std::filesystem::create_directory("Logs");

    auto now = std::chrono::system_clock::now();
    auto t = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
    std::string build;

#ifndef NDEBUG
    build = "_debug";
#else
    build = "_release";
#endif

#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << "Logs/" << std::put_time(&tm, "%Y_%m_%d_%H_%M_%S") << build << ".log";

    m_file.open(oss.str(), std::ios::out);
}

Logger& Logger::GetInstance()
{
    static Logger instance;

    return instance;
}

Logger& Logger::Log(const char* type, const char* file, size_t line)
{
    auto t = std::time(nullptr);
    std::tm tm{};
    std::string path = std::filesystem::relative(file, std::filesystem::path(__FILE__).parent_path()).string();

#ifdef WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    if (m_isFirst)
        m_isFirst = false;
    else
        *this << "\n";

    *this << "[" << type << "][" << std::put_time(&tm, "%H:%M:%S") << "][" << path << ":" << line << "] ";

    return *this;
}

void Logger::LogDebug(const char* file, size_t line, const char* fmt, ...)
{
#ifndef NDEBUG
    char buffer[4096] = { 0 };
    va_list args;

    va_start(args, fmt);
    vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, fmt, args);
    va_end(args);
    sLogger.Log("DEBUG", file, line) << buffer;
#endif
}

void Logger::LogType(const char* type, const char* file, size_t line, const char* fmt, ...)
{
    char buffer[4096] = { 0 };
    va_list args;

    va_start(args, fmt);
    vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, fmt, args);
    va_end(args);

    sLogger.Log(type, file, line) << buffer;
}
