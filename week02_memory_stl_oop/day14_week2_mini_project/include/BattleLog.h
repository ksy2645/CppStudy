#pragma once

#include <string>
#include <queue>
#include <stack>

class BattleLog
{
public:
    void AddEventLog(const std::string &message);
    void PrintAndClearEventLogs();

    void AddHistory(const std::string &message);
    void PrintRecentHistory();

private:
    std::queue<std::string> mEventLogs;
    std::stack<std::string> mHistoryLogs;
};