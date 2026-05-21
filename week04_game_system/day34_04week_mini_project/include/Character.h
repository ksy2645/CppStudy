#pragma once

#include <string>
#include <functional>
#include <vector>

#include "InventoryComponent.h"
#include "HealthComponent.h"
#include "SaveData.h"
#include "Logger.h"

enum class EUseItemErr
{
    Success,
    InvalidItemData,
    InvalidType,
    NotUseItem,
    NotEnoughCount,
    InvalidHealAmount,
    FullHP,
    CannotRemoveItem
};

struct UseItemResult
{
    EUseItemErr ErrCode = EUseItemErr::Success;
    std::string Message;
    bool IsSuccess() const { return EUseItemErr::Success == ErrCode; }
};

class Character
{
public:
    using UseItemCallback = std::function<void(int32_t id, int32_t count, bool isSuccess, const std::string &message)>;

public:
    Character(const std::string &name, int32_t hp, int32_t maxHP, int32_t maxInventorySlot, int32_t attackPower, int32_t defensePower);

    void TakeDamage(int32_t amount);
    void Heal(int32_t amount);
    bool IsDead() const;
    UseItemResult UseItem(int32_t id);

    InventoryComponent &GetInventory();
    const InventoryComponent &GetInventory() const;

    const std::string &GetName() const;
    int32_t GetHP() const;
    int32_t GetMaxHP() const;
    int32_t GetAttackPower() const;
    int32_t GetDefensePower() const;

    // callbacks
    void BindBattleEvents(Logger &battleLogs);
    void BindInvenEvents(Logger &invenLogs);
    int32_t AddOnUseItem(const UseItemCallback &callback);
    void RemoveOnUseItem(int32_t handle);
    //

    PlayerSaveData MakePlayerData() const;
    void LoadFromSaveData(const PlayerSaveData &saveData);

    void PrintStatus() const;

private:
    void NotifyUseItem(int32_t id, int32_t count, bool isSuccess, const std::string &message);
    UseItemResult ApplyItemEffect(const ItemData *itemData);
    UseItemResult ApplyConsumableItemEffect(const ItemData *itemData);
    UseItemResult CanApplyItemEffect(const ItemData *itemData) const;
    UseItemResult CanApplyConsumableItemEffect(const ItemData *itemData) const;

    UseItemResult Fail(EUseItemErr errCode, const std::string &message) const;
    UseItemResult Success() const;

private:
    std::string mName;
    int32_t mAttackPower;
    int32_t mDefensePower;

    HealthComponent mHealth;
    InventoryComponent mInventory;

    std::vector<UseItemCallback> mOnUseItemCallbacks;
};