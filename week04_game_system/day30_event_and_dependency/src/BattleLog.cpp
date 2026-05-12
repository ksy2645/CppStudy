#include "BattleLog.h"
#include <iostream>

BattleLog::BattleLog(const std::string &name)
    : mName(name)
{
}

void BattleLog::AddLog(const std::string &str)
{
    mLogs.push_back(str);
}

void BattleLog::PrintAll() const
{
    std::cout << "[" << mName << " logs]" << '\n';
    for (const std::string &log : mLogs)
    {
        std::cout << log << '\n';
    }
}

void BattleLog::Clear()
{
    mLogs.clear();
}
