#include "include/Logger.hpp"

// ==== Logger ====

Logger::Logger(const std::string& name, const std::string& file_path, size_t max_file_size, size_t max_files) {
    // Queue size tuned for moderate load
    constexpr std::size_t queue_size = 8192;
    constexpr std::size_t thread_count = 1;

    _threadPool = std::make_shared<spdlog::details::thread_pool>(
        queue_size,
        thread_count
    );

    auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
        file_path,
        max_file_size,
        max_files,
        true
    );

    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();

    std::vector<spdlog::sink_ptr> sinks{ file_sink, console_sink };

    _logger = std::make_shared<spdlog::async_logger>(
        name,
        sinks.begin(),
        sinks.end(),
        _threadPool,
        spdlog::async_overflow_policy::block
    );

    _logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");

    _logger->set_level(spdlog::level::info);
}

Logger::~Logger() {
    if (_logger) {
        _logger->flush();
        _logger->set_level(spdlog::level::off);
        _logger.reset();
    }

    _threadPool.reset();
}

// When moving we assume there is no logging going on while it is being moved

Logger::Logger(Logger&& other) noexcept {
    _logger = std::move(other._logger);
    _threadPool = std::move(other._threadPool);
}

Logger& Logger::operator=(Logger&& other) noexcept {
    if (this != &other) {
        _logger = std::move(other._logger);
        _threadPool = std::move(other._threadPool);
    }

    return *this;
}

void Logger::setLevel(Level level) {
    _logger->set_level(toSpdLevel(level));
}

spdlog::level::level_enum Logger::toSpdLevel(Level level) {
    switch (level) {
    case Level::Trace: return spdlog::level::trace;
    case Level::Debug: return spdlog::level::debug;
    case Level::Info: return spdlog::level::info;
    case Level::Warn: return spdlog::level::warn;
    case Level::Error: return spdlog::level::err;
    case Level::Critical: return spdlog::level::critical;
    case Level::Off: return spdlog::level::off;
    }

    return spdlog::level::info;
}