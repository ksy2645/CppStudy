#include <iostream>

#include "BattleLog.h"

void BattleLog::AddEventLog(const std::string &message)
{
    mEventLogs.push(message);
}

void BattleLog::PrintAndClearEventLogs()
{
    std::cout << "===== Event Log =====\n";
    while (!mEventLogs.empty())
    {
        std::cout << mEventLogs.front() << '\n';
        mEventLogs.pop();
    }
}

void BattleLog::AddHistory(const std::string &message)
{
    mHistoryLogs.push(message);
}

void BattleLog::PrintRecentHistory()
{
    std::stack<std::string> temp = mHistoryLogs;

    std::cout << "==== Recent History ====\n";
    while (!temp.empty())
    {
        std::cout << temp.top() << '\n';
        temp.pop();
    }
}
