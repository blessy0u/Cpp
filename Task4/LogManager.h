#pragma once
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <mutex>

enum class LogLevel {
    INFO = 0,
    WARNING = 1,
    ERROR = 2,
    DEBUG = 3
};

class LogManager {
private:
    std::ofstream logFile;
    std::mutex mtx;
    static LogManager* instance;

    LogManager();

    std::string getCurrentTime();
    std::string levelToString(LogLevel level);

public:
    static LogManager* getInstance();
    void log(LogLevel level, const std::string& message);
    ~LogManager();
};

// Logging macros
#define LOG_INFO(msg) LogManager::getInstance()->log(LogLevel::INFO, msg)
#define LOG_WARNING(msg) LogManager::getInstance()->log(LogLevel::WARNING, msg)
#define LOG_ERROR(msg) LogManager::getInstance()->log(LogLevel::ERROR, msg)
#define LOG_DEBUG(msg) LogManager::getInstance()->log(LogLevel::DEBUG, msg)