#pragma once

#include <memory>
#include <string>

#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

// ==== Logger ====

class Logger {
public:
	// The log level (will include a small [Level] header for each log)
	enum class Level {
		Trace,
		Debug,
		Info,
		Warn,
		Error,
		Critical,
		Off
	};

	// Constructor
	Logger(const std::string& name, const std::string& filepath, size_t maxFileSize = 10 * 1024 * 1024, size_t maxFiles = 5);

	// Destructor
	~Logger();

	Logger(Logger&& other) noexcept;
	Logger& operator=(Logger&& other) noexcept;

	Logger(const Logger&) = delete;
	Logger& operator=(const Logger&) = delete;

	// Sets the level
	void setLevel(Level level);

	// Logs based off level
	template<typename... Args>
	void trace(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->trace(fmt, std::forward<Args>(args)...);
	}

	template<typename... Args>
	void debug(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->debug(fmt, std::forward<Args>(args)...);
	}

	template<typename... Args>
	void info(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->info(fmt, std::forward<Args>(args)...);
	}

	template<typename... Args>
	void warn(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->warn(fmt, std::forward<Args>(args)...);
	}

	template<typename... Args>
	void error(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->error(fmt, std::forward<Args>(args)...);
	}

	template<typename... Args>
	void critical(fmt::format_string<Args...> fmt, Args&&... args) {
		_logger->critical(fmt, std::forward<Args>(args)...);
	}

private:
	std::shared_ptr<spdlog::logger> _logger;
	std::shared_ptr<spdlog::details::thread_pool> _threadPool;


	static spdlog::level::level_enum toSpdLevel(Level level);
};