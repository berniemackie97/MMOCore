#pragma once

#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>

namespace mmocore::engine::core {

/** Severity levels supported by the built-in logger. */
enum class LogLevel {
    Trace = 0,
    Debug,
    Info,
    Warn,
    Error,
    Critical
};

/**
 * @brief Thread-safe utility logger used by early bootstrapping code.
 *
 * The production build will eventually replace this with a richer logging
 * backend, but keeping a simple implementation here greatly simplifies unit
 * testing and cross-platform bring-up.
 */
class Logger {
public:
    using Sink = std::function<void(LogLevel level, std::string_view message)>;

    static void set_level(LogLevel level) noexcept;
    static LogLevel level() noexcept;

    static void set_sink(Sink sink);

    static void log(LogLevel level, std::string_view message);

    static void trace(std::string_view message);
    static void debug(std::string_view message);
    static void info(std::string_view message);
    static void warn(std::string_view message);
    static void error(std::string_view message);
    static void critical(std::string_view message);

    static std::string_view level_to_string(LogLevel level) noexcept;
};

}  // namespace mmocore::engine::core
