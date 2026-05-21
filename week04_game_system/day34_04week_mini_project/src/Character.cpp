#include "Character.h"

#include <iostream>

Character::Character(const std::string &name, int32_t hp, int32_t maxHP, int32_t maxInventorySlot, int32_t attackPower, int32_t defensePower)
    : mName(name), mAttackPower(attackPower), mDefensePower(defensePower), mHealth(hp, maxHP), mInventory(maxInventorySlot)
{
    if (mAttackPower < 0)
    {
        mAttackPower = 0;
    }

    if (mDefensePower < 0)
    {
        mDefensePower = 0;
    }
}

void Character::TakeDamage(int32_t amount)
{
    amount -= mDefensePower;
    mHealth.TakeDamage(amount);
}

void Character::Heal(int32_t amount)
{
    mHealth.Heal(amount);
}

bool Character::IsDead() const
{
    return mHealth.IsDead();
}

UseItemResult Character::UseItem(int32_t id)
{
    const int32_t useItemCount = 1;
    // check condition
    const ItemData *itemData = mInventory.FindItemData(id);
    if (nullptr == itemData)
    {
        NotifyUseItem(id, useItemCount, false, "Use Item Fail: invalid ItemData.");
        return Fail(EUseItemErr::InvalidItemData, "Use Item Fail: Invalid ItemData");
    }

    // check apply -> remove -> use apply
    { // check apply
        const UseItemResult rv = CanApplyItemEffect(itemData);
        if (false == rv.IsSuccess())
        {
            NotifyUseItem(id, useItemCount, false, "Use Item Fail: " + rv.Message);
            return rv;
        }
    }

    { // remove
        const InventoryResult rv = mInventory.RemoveItem(id, useItemCount);
        if (false == rv.IsSuccess())
        {
            NotifyUseItem(id, useItemCount, false, "Use Item Fail: " + rv.Message);
            return Fail(EUseItemErr::CannotRemoveItem, "Use Item Fail: " + rv.Message);
        }
    }

    { // apply
        const UseItemResult rv = ApplyItemEffect(itemData);
        if (false == rv.IsSuccess())
        {
            NotifyUseItem(id, useItemCount, false, "Use Item Fail: " + rv.Message);
            return rv;
        }
    }

    NotifyUseItem(id, useItemCount, true, "");

    return Success();
}

const InventoryComponent &Character::GetInventory() const
{
    return mInventory;
}

const std::string &Character::GetName() const
{
    return mName;
}

int32_t Character::GetHP() const
{
    return mHealth.GetHP();
}

int32_t Character::GetMaxHP() const
{
    return mHealth.GetMaxHP();
}

int32_t Character::GetAttackPower() const
{
    return mAttackPower;
}

int32_t Character::GetDefensePower() const
{
    return mDefensePower;
}

void Character::BindBattleEvents(Logger &battleLogs)
{
    mHealth.AddOnDamaged(
        [this, &battleLogs](int32_t oldHP, int32_t hp, int32_t maxHP, int32_t amount)
        {
            std::string log(
                mName + " took " + std::to_string(amount) + " damage. " +
                std::to_string(oldHP) + "->" + std::to_string(hp) + "/" + std::to_string(maxHP));
            battleLogs.AddLog(log);
        });

    mHealth.AddOnHealed(
        [this, &battleLogs](int32_t oldHP, int32_t hp, int32_t maxHP, int32_t amount)
        {
            std::string log(
                mName + " has recovered by " + std::to_string(amount) + ". " +
                std::to_string(oldHP) + "->" + std::to_string(hp) + "/" + std::to_string(maxHP));
            battleLogs.AddLog(log);
        });

    mHealth.AddOnDied(
        [this, &battleLogs]()
        {
            battleLogs.AddLog(mName + " is dead.");
        });

    AddOnUseItem(
        [this, &battleLogs](int32_t id, int32_t count, bool isSuccess, const std::string &message)
        {
            if (isSuccess)
            {
                battleLogs.AddLog(mName + " use item. id: " + std::to_string(id) + ", count: " + std::to_string(count));
            }
            else
            {
                battleLogs.AddLog(mName + " use item fail. " + message);
            }
        });
}

void Character::BindInvenEvents(Logger &invenLogs)
{
    mInventory.AddOnAddedItem(
        [this, &invenLogs](int32_t id, int32_t count)
        {
            invenLogs.AddLog(mName + " added item. id: " + std::to_string(id) + ", count: " + std::to_string(count));
        });

    mInventory.AddOnRemovedItem(
        [this, &invenLogs](int32_t id, int32_t count)
        {
            invenLogs.AddLog(mName + " removed item. id: " + std::to_string(id) + ", count: " + std::to_string(count));
        });
}

int32_t Character::AddOnUseItem(const UseItemCallback &callback)
{
    mOnUseItemCallbacks.push_back(callback);
    return mOnUseItemCallbacks.size() - 1;
}

void Character::RemoveOnUseItem(int32_t handle)
{
    if (handle < 0 || mOnUseItemCallbacks.size() <= handle)
    {
        return;
    }

    mOnUseItemCallbacks[handle] = nullptr;
}

PlayerSaveData Character::MakePlayerData() const
{
    PlayerSaveData playerData;
    playerData.Name = mName;
    playerData.AttackPower = mAttackPower;
    playerData.DefensePower = mDefensePower;
    playerData.HP = mHealth.GetHP();
    playerData.MaxHP = mHealth.GetMaxHP();
    playerData.Inventory = mInventory.MakeSaveData();

    return playerData;
}

void Character::LoadFromSaveData(const PlayerSaveData &saveData)
{
    mName = saveData.Name;
    mAttackPower = saveData.AttackPower;
    mDefensePower = saveData.DefensePower;
    mHealth.SetMaxHP(saveData.MaxHP);
    mHealth.SetHP(saveData.HP);
    mInventory.LoadFromSaveData(saveData.Inventory);
}

void Character::PrintStatus() const
{
    std::cout << "===== Character Status =====\n";
    std::cout << "Name: " << mName << '\n';
    std::cout << "HP: " << mHealth.GetHP() << "/" << mHealth.GetMaxHP() << '\n';
    std::cout << "Attack Power: " << mAttackPower << '\n';
    std::cout << "Defense Power: " << mDefensePower << '\n';
}

void Character::NotifyUseItem(int32_t id, int32_t count, bool isSuccess, const std::string &message)
{
    for (const UseItemCallback &callback : mOnUseItemCallbacks)
    {
        if (callback)
        {
            callback(id, count, isSuccess, message);
        }
    }
}

UseItemResult Character::ApplyItemEffect(const ItemData *itemData)
{
    if (nullptr == itemData)
    {
        return Fail(EUseItemErr::InvalidItemData, "Apply Item Fail: Invalid ItemData");
    }

    UseItemResult rv;
    switch (itemData->Type)
    {
    case EItemType::Consumable:
        return ApplyConsumableItemEffect(itemData);
    default:
        return Fail(EUseItemErr::NotUseItem, "Apply Item Fail: It is not a used item");
    }
}

UseItemResult Character::ApplyConsumableItemEffect(const ItemData *itemData)
{
    const UseItemResult rv = CanApplyConsumableItemEffect(itemData);
    if (false == rv.IsSuccess())
    {
        return rv;
    }

    Heal(itemData->HealAmount);

    return Success();
}

UseItemResult Character::CanApplyItemEffect(const ItemData *itemData) const
{
    if (nullptr == itemData)
    {
        return Fail(EUseItemErr::InvalidItemData, "Apply Item Fail: Invalid ItemData");
    }

    UseItemResult rv;
    switch (itemData->Type)
    {
    case EItemType::Consumable:
        return CanApplyConsumableItemEffect(itemData);
    default:
        return Fail(EUseItemErr::NotUseItem, "Apply Item Fail: It is not a used item");
    }

    return Success();
}

UseItemResult Character::CanApplyConsumableItemEffect(const ItemData *itemData) const
{
    if (nullptr == itemData)
    {
        return Fail(EUseItemErr::InvalidItemData, "Apply Item Fail: Invalid ItemData");
    }

    if (EItemType::Consumable != itemData->Type)
    {
        return Fail(EUseItemErr::InvalidType, "Apply Item Fail: Invalid type");
    }

    if (itemData->HealAmount <= 0)
    {
        return Fail(EUseItemErr::InvalidHealAmount, "Apply Item Fail: Invalid heal amount");
    }

    if (mHealth.IsFullHP())
    {
        return Fail(EUseItemErr::FullHP, "Apply Item Fail: Health point is full");
    }

    return Success();
}

UseItemResult Character::Fail(EUseItemErr errCode, const std::string &message) const
{
    return UseItemResult{errCode, message};
}

UseItemResult Character::Success() const
{
    return UseItemResult{EUseItemErr::Success, ""};
}

InventoryComponent &Character::GetInventory()
{
    return mInventory;
}
