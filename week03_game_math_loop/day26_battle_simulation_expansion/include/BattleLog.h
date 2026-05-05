#pragma once

#include <vector>
#include <string>

class BattleLog
{
public:
    void AddLog(const std::string &str);
    void PrintAll() const;
    void Clear();

private:
    std::vector<std::string> mLogs;
};