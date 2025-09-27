#include "mmocore/engine/core/logger.hpp"

#include <atomic>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>

namespace {

using mmocore::engine::core::LogLevel;
using mmocore::engine::core::Logger;

std::atomic<LogLevel> g_log_level{LogLevel::Info};
Logger::Sink g_custom_sink{};
std::mutex g_sink_mutex;
std::mutex g_console_mutex;

void default_console_sink(LogLevel level, std::string_view message) {
    std::ostream& stream = level >= LogLevel::Warn ? std::cerr : std::clog;
    std::scoped_lock lock(g_console_mutex);
    stream << message << std::endl;
}

std::string build_prefix(LogLevel level) {
    const auto now = std::chrono::system_clock::now();
    const std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);

    std::tm local_time{};
#if defined(_WIN32)
    localtime_s(&local_time, &now_time_t);
#else
    localtime_r(&now_time_t, &local_time);
#endif

    std::ostringstream oss;
    oss << '[' << std::put_time(&local_time, "%H:%M:%S") << ']'
        << '[' << Logger::level_to_string(level) << "] ";
    return oss.str();
}

}  // namespace

namespace mmocore::engine::core {

void Logger::set_level(LogLevel level) noexcept {
    g_log_level.store(level, std::memory_order_relaxed);
}

LogLevel Logger::level() noexcept {
    return g_log_level.load(std::memory_order_relaxed);
}

void Logger::set_sink(Sink sink) {
    std::scoped_lock lock(g_sink_mutex);
    g_custom_sink = std::move(sink);
}

void Logger::log(LogLevel level, std::string_view message) {
    if (static_cast<int>(level) < static_cast<int>(Logger::level())) {
        return;
    }

    const std::string formatted = build_prefix(level) + std::string{message};

    Sink sink_copy;
    {
        std::scoped_lock lock(g_sink_mutex);
        sink_copy = g_custom_sink;
    }

    if (sink_copy) {
        sink_copy(level, formatted);
    } else {
        default_console_sink(level, formatted);
    }
}

void Logger::trace(std::string_view message) { log(LogLevel::Trace, message); }
void Logger::debug(std::string_view message) { log(LogLevel::Debug, message); }
void Logger::info(std::string_view message) { log(LogLevel::Info, message); }
void Logger::warn(std::string_view message) { log(LogLevel::Warn, message); }
void Logger::error(std::string_view message) { log(LogLevel::Error, message); }
void Logger::critical(std::string_view message) { log(LogLevel::Critical, message); }

std::string_view Logger::level_to_string(LogLevel level) noexcept {
    switch (level) {
        case LogLevel::Trace:
            return "TRACE";
        case LogLevel::Debug:
            return "DEBUG";
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warn:
            return "WARN";
        case LogLevel::Error:
            return "ERROR";
        case LogLevel::Critical:
            return "CRITICAL";
        default:
            return "UNKNOWN";
    }
}

}  // namespace mmocore::engine::core
