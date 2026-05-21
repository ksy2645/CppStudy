#include "SaveSystem.h"

#include <fstream>
#include <sstream>
#include <iomanip>

#include "Character.h"

namespace
{
    constexpr const char *SAVE_DATA_PATH_PLAYER = "../save/save_data_player.txt";
    constexpr const char *SAVE_TAG_PLAYER_NAME = "PlayerName";
    constexpr const char *SAVE_TAG_PLAYER_ATTACKPOWER = "PlayerAttackPower";
    constexpr const char *SAVE_TAG_PLAYER_DEFENSEPOWER = "PlayerDefensePower";
    constexpr const char *SAVE_TAG_PLAYER_HP = "PlayerHP";
    constexpr const char *SAVE_TAG_PLAYER_MAXHP = "PlayerMaxHP";
    constexpr const char *SAVE_TAG_INVEN_MAXSLOTCOUNT = "InvenMaxSlotCount";
    constexpr const char *SAVE_TAG_INVEN_ITEM = "Item";
    constexpr const char SAVE_SPLITTER = '\t';
}

SaveSystem::SaveSystem()
    : mPlayerDataPath(SAVE_DATA_PATH_PLAYER)
{
}

SaveSystem::SaveSystem(const char *playerDataPath)
{
    mPlayerDataPath = playerDataPath;
}

SaveResult SaveSystem::SavePlayerDataToFile(const PlayerSaveData &playerData)
{
    std::ofstream outFile(mPlayerDataPath);
    if (false == outFile.is_open())
    {
        return Fail(ESaveErr::FstreamIsNotOpen, "Save Fail : File Stream is not open.");
    }

    outFile << SAVE_TAG_PLAYER_NAME << SAVE_SPLITTER << std::quoted(playerData.Name) << '\n';
    outFile << SAVE_TAG_PLAYER_ATTACKPOWER << SAVE_SPLITTER << playerData.AttackPower << '\n';
    outFile << SAVE_TAG_PLAYER_DEFENSEPOWER << SAVE_SPLITTER << playerData.DefensePower << '\n';
    outFile << SAVE_TAG_PLAYER_HP << SAVE_SPLITTER << playerData.HP << '\n';
    outFile << SAVE_TAG_PLAYER_MAXHP << SAVE_SPLITTER << playerData.MaxHP << '\n';
    outFile << SAVE_TAG_INVEN_MAXSLOTCOUNT << SAVE_SPLITTER << playerData.Inventory.MaxSlotCount << '\n';

    for (const InvenSlotSaveData &slotSaveData : playerData.Inventory.Slots)
    {
        outFile << SAVE_TAG_INVEN_ITEM << SAVE_SPLITTER << slotSaveData.Id << SAVE_SPLITTER << slotSaveData.Count << '\n';
    }

    return Success();
}

SaveResult SaveSystem::LoadPlayerDataFromFile(PlayerSaveData &outPlayerData)
{
    std::ifstream inFile(mPlayerDataPath);
    if (false == inFile.is_open())
    {
        return Fail(ESaveErr::FstreamIsNotOpen, "Load Fail : File Stream is not open.");
    }

    PlayerSaveData newPlayerData;
    std::string line;
    std::string tag;
    while (std::getline(inFile, line))
    {
        std::stringstream iss(line);
        if (!(iss >> tag))
        {
            continue;
        }

        if (tag == SAVE_TAG_PLAYER_NAME)
        {
            if (!(iss >> std::quoted(newPlayerData.Name)))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
        }
        else if (tag == SAVE_TAG_PLAYER_ATTACKPOWER)
        {
            if (!(iss >> newPlayerData.AttackPower))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
        }
        else if (tag == SAVE_TAG_PLAYER_DEFENSEPOWER)
        {
            if (!(iss >> newPlayerData.DefensePower))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
        }
        else if (tag == SAVE_TAG_PLAYER_HP)
        {
            if (!(iss >> newPlayerData.HP))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
        }
        else if (tag == SAVE_TAG_PLAYER_MAXHP)
        {
            if (!(iss >> newPlayerData.MaxHP))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
        }
        else if (tag == SAVE_TAG_INVEN_MAXSLOTCOUNT)
        {
            if (!(iss >> newPlayerData.Inventory.MaxSlotCount))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
        }
        else if (tag == SAVE_TAG_INVEN_ITEM)
        {
            InvenSlotSaveData slotSaveData;
            if (!(iss >> slotSaveData.Id >> slotSaveData.Count))
            {
                return Fail(ESaveErr::InvalidData, "Load Fail : Invalid Data.");
            }
            newPlayerData.Inventory.Slots.push_back(std::move(slotSaveData));
        }
        else
        {
            return Fail(ESaveErr::UndefinedTag, "Load Fail : Undefined Tag." + tag);
        }
    }

    outPlayerData = std::move(newPlayerData);
    return Success();
}

SaveResult SaveSystem::Fail(ESaveErr errEnum, const std::string &errStr)
{
    return SaveResult{errEnum, errStr};
}

SaveResult SaveSystem::Success()
{
    return SaveResult{ESaveErr::Success, ""};
}

const char *ToString(ESaveErr errEnum)
{
    switch (errEnum)
    {
    case ESaveErr::Success:
        return "Success";
    case ESaveErr::FstreamIsNotOpen:
        return "FstreamIsNotOpen";
    case ESaveErr::InvalidData:
        return "InvalidData";
    case ESaveErr::UndefinedTag:
        return "UndefinedTag";
    default:
        return "Undefined";
    }
}
