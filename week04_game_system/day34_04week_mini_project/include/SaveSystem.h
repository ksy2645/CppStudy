#pragma once

#include <string>

#include "SaveData.h"

enum class ESaveErr
{
    Success,
    FstreamIsNotOpen,
    InvalidData,
    UndefinedTag
};
const char *ToString(ESaveErr errEnum);

struct SaveResult
{
    ESaveErr ErrCode = ESaveErr::Success;
    std::string Message;
    bool IsSuccess() const { return ESaveErr::Success == ErrCode; }
};

class SaveSystem
{
public:
    SaveSystem();
    SaveSystem(const char *playerDataPath);

    SaveResult SavePlayerDataToFile(const PlayerSaveData &playerData);
    [[nodiscard]] SaveResult LoadPlayerDataFromFile(PlayerSaveData &outPlayerData);

private:
    SaveResult Fail(ESaveErr errEnum, const std::string &errStr);
    SaveResult Success();

private:
    std::string mPlayerDataPath;
};