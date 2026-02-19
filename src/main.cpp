#include "include/Logger.hpp"

#include <thread>
#include <vector>
#include <iostream>
#include <filesystem>
#include <cassert>

int main() {
    const std::string logFile = "test_logs/app.log";

    std::filesystem::create_directories("test_logs");

    Logger logger("TestLogger", logFile, 1024 * 1024, 3);

    logger.setLevel(Logger::Level::Trace);

    // Basic Level Test
    logger.trace("Trace message: {}", 1);
    logger.debug("Debug message: {}", 2);
    logger.info("Info message: {}", 3);
    logger.warn("Warn message: {}", 4);
    logger.error("Error message: {}", 5);
    logger.critical("Critical message: {}", 6);

    std::cout << "Basic logging done.\n";

    // Level Filtering Test
    logger.setLevel(Logger::Level::Warn);

    logger.info("This should NOT appear");
    logger.warn("This SHOULD appear");

    std::cout << "Level filtering test done.\n";

    // Move Test
    Logger movedLogger = std::move(logger);

    movedLogger.info("Logging after move works.");

    std::cout << "Move semantics test done.\n";

    // Multithreaded Stress Test
    movedLogger.setLevel(Logger::Level::Info);

    constexpr int threadCount = 8;
    constexpr int messagesPerThread = 1000;

    std::vector<std::thread> threads;

    for (int t = 0; t < threadCount; ++t) {
        threads.emplace_back([t, &movedLogger]() {
            for (int i = 0; i < messagesPerThread; ++i) {
                movedLogger.info("Thread {} message {}", t, i);
            }
            });
    }

    for (auto& th : threads)
        th.join();

    std::cout << "Multithreaded logging test done.\n";

    // File existence check
    assert(std::filesystem::exists(logFile) && "Log file was not created!");

    std::cout << "Log file exists.\n";

    std::cout << "All tests completed.\n";
}