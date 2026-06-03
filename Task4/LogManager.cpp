#include "LogManager.h"
#include <iostream>
#include <iomanip>

// Определение статической переменной (ТОЛЬКО ЗДЕСЬ!)
LogManager* LogManager::instance = nullptr;

LogManager::LogManager() {
    logFile.open("application.log", std::ios::app);
    if (!logFile.is_open()) {
        throw std::runtime_error("Cannot open log file");
    }
}

std::string LogManager::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
    
    std::tm tm;
    localtime_s(&tm, &time_t);
    
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") 
        << "." << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

std::string LogManager::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::DEBUG: return "DEBUG";
        default: return "UNKNOWN";
    }
}

LogManager* LogManager::getInstance() {
    if (!instance) {
        instance = new LogManager();
    }
    return instance;
}

void LogManager::log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(mtx);
    if (logFile.is_open()) {
        logFile << getCurrentTime() << " | "
               << std::setw(7) << std::left << levelToString(level)
               << " | " << message << std::endl;
        logFile.flush();
    }
}

LogManager::~LogManager() {
    if (logFile.is_open()) {
        logFile.close();
    }
}