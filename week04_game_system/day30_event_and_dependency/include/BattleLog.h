#pragma once

#include <string>
#include <vector>

class BattleLog
{
public:
    BattleLog(const std::string &name);

    void AddLog(const std::string &str);
    void PrintAll() const;
    void Clear();

private:
    std::string mName;
    std::vector<std::string> mLogs;
};