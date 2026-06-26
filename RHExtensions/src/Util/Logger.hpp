#pragma once

#include <filesystem>
#include <fstream>
#include <string>

#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

#if defined(__GNUC__) || defined(__clang__)
#define PRINTF_LIKE(fmt_index, first_arg) __attribute__((format(printf, fmt_index, first_arg)))
#else
#define PRINTF_LIKE(fmt_index, first_arg)
#endif

class Logger
{
public:
    static Logger& GetInstance();

    NOINLINE PRINTF_LIKE(3, 4) static void LogDebug(const char* file, size_t line, const char* fmt, ...);
    NOINLINE PRINTF_LIKE(4, 5) static void LogType(const char* type, const char* file, size_t line, const char* fmt, ...);

private:
    std::ofstream m_file;
    bool m_isFirst = true;

    Logger();
    Logger(const Logger&) = delete;
    Logger(Logger&&) = delete;
    ~Logger() = default;

    Logger& Log(const char* chr, const char* file, size_t line);

    template <typename T>
    Logger& operator<<(T const& obj)
    {
        m_file << obj;
        m_file.flush();

        return *this;
    }

    Logger& operator=(const Logger&) = delete;
    Logger& operator=(Logger&&) = delete;
};

#define LOG_DEBUG(fmt, ...) Logger::LogDebug(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) Logger::LogType("ERROR", __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...) Logger::LogType("INFO", __FILE__, __LINE__, fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...) Logger::LogType("WARN", __FILE__, __LINE__, fmt, ##__VA_ARGS__)

#define sLogger Logger::GetInstance()
