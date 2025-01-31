#ifndef PROJECT_LOGS_HPP
#define PROJECT_LOGS_HPP

#include <string>
#include <sstream>
#include <iostream>
#include <cstring>
#include <chrono>
#include <iomanip>

template <class... Args> void Log(const char* format, Args&&... args);
template <class... Args> void LogError(const char* format, Args&&... args);

namespace LogsInternal
{
    struct LogContext
    {
        const char* m_format = nullptr;
        int m_formatSize = 0;
        int m_index = 0;
        std::stringstream m_stream{};
    };

    inline std::string GetLocalTimeStr()
    {
        const auto now = std::chrono::system_clock::now();
        time_t time = std::chrono::system_clock::to_time_t(now);
        std::tm tm{};
#if defined(_MSC_VER)
        localtime_s(&tm, &time);
#else
        tm = *std::localtime(&time);
#endif  
        std::stringstream ss{};
        ss << std::put_time(&tm, "%H:%M:%S");
        return ss.str();
    }

    template<typename T, class... Args>
    void FormatLog(LogContext& context, T&& current, Args&&... args)
    {
        while (context.m_index < context.m_formatSize)
        {
            if (context.m_format[context.m_index] == '{' && context.m_format[context.m_index + 1] == '}')
            {
                context.m_index = context.m_index + 2;
                context.m_stream << current;
                FormatLog(context, std::forward<Args>(args)...);
            }
            else
            {
                context.m_stream << context.m_format[context.m_index];
            }
            context.m_index++;
        }
    }

    inline void FormatLog(LogContext& context)
    {
        while (context.m_index < context.m_formatSize)
        {
            context.m_stream << context.m_format[context.m_index];
            context.m_index++;
        }
    }

    inline LogContext GetNewLogContext(const char* format)
    {
        return LogContext
        {
            .m_format = format,
            .m_formatSize = static_cast<int>(strlen(format))
        };
    }
} // namespace LogsInternal

namespace LogFormat
{
    inline std::string Green(const std::string& text)
    {
        return "\033[32m" + text + "\033[0m";
    }

    inline std::string BoldAndRed(const std::string& text)
    {
        return "\033[1;31m" + text + "\033[0m";
    }
} // namespace LogsFormat

template <class... Args>
void Log(const char* format, Args&&... args)
{
    LogsInternal::LogContext context = LogsInternal::GetNewLogContext(format);
    context.m_stream << "LOG   [" << LogsInternal::GetLocalTimeStr() << "]: ";
    if constexpr (sizeof...(args) > 0)
    {
        LogsInternal::FormatLog(context, std::forward<Args>(args)...);
    }
    else
    {
        LogsInternal::FormatLog(context);
    }
    std::cout << LogFormat::Green(context.m_stream.str()) << "\n";
}

template <class... Args>
void LogError(const char* format, Args&&... args)
{
    LogsInternal::LogContext context = LogsInternal::GetNewLogContext(format);
    context.m_stream << "ERROR [" << LogsInternal::GetLocalTimeStr() << "]: ";
    if constexpr (sizeof...(args) > 0)
    {
        LogsInternal::FormatLog(context, std::forward<Args>(args)...);
    }
    else
    {
        LogsInternal::FormatLog(context);
    }
    std::cerr << LogFormat::BoldAndRed(context.m_stream.str()) << "\n";
}

#endif // PROJECT_LOGS_HPP