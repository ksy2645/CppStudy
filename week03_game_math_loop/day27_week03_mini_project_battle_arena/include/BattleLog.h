#pragma once

#include <string>
#include <vector>

class BattleLog
{
public:
    void Add(const std::string &str);
    void PrintAll() const;
    void Clear();

private:
    std::vector<std::string> mLogs;
};