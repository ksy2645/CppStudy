#pragma once
#include <string>
#include <vector>

class Logger
{
public:
    Logger(const std::string &name);

    void AddLog(const std::string &log);
    void Clear();
    void PrintAll() const;

private:
    std::string mName;
    std::vector<std::string> mLogs;
};