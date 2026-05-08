#include "BattleLog.h"

#include <iostream>

void BattleLog::Add(const std::string &str)
{
    mLogs.push_back(str);
}

void BattleLog::PrintAll() const
{
    for (const std::string &log : mLogs)
    {
        std::cout << log << '\n';
    }
}

void BattleLog::Clear()
{
    mLogs.clear();
}
