#include "Logger.h"
#include <iostream>

Logger::Logger(const std::string &name)
    : mName(name)
{
}

void Logger::AddLog(const std::string &log)
{
    mLogs.push_back(log);
}

void Logger::Clear()
{
    mLogs.clear();
}

void Logger::PrintAll() const
{
    std::cout << "===== " << mName << " =====\n";
    for (const std::string &log : mLogs)
    {
        std::cout << log << '\n';
    }
}
