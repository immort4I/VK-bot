#include "Logger.h"
#include <fstream>
#include <ctime>

void Logger::log(const std::string& msg) {
    std::ofstream file("bot.log", std::ios::app);

    std::time_t now = std::time(nullptr);

    std::tm tm;
#ifdef _WIN32
    localtime_s(&tm, &now);
#else
    tm = *std::localtime(&now);
#endif

    char buffer[100];
    std::strftime(buffer, sizeof(buffer),
        "%Y-%m-%d %H:%M:%S",
        &tm);

    file << "[" << buffer << "] " << msg << "\n";
}