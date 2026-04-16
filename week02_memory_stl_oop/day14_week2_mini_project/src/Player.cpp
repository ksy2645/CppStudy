#include <iostream>

#include "Player.h"
#include "ItemData.h"

Player::Player(const std::string &name, int64_t hp, int64_t maxHp, int64_t attackPower)
    : Entity(name, hp, maxHp, attackPower, EntityType::Player)
{
    mInventory.clear();
}

void Player::Act()
{
    std::cout << mName << "dances with you.\n";
}

void Player::Attack(Entity &target)
{
    if (target.GetType() != EntityType::Monster)
    {
        return;
    }

    std::cout << mName << " attacks " << target.GetName() << ".\n";
    target.TakeDamage(mAttackPower);
}

bool Player::UsePotion()
{
    std::cout << "Attempt to use a potion.\n";
    ItemData *foundPotionItem = FindItemData(mInventory, "Potion");
    if (foundPotionItem == nullptr || foundPotionItem->count <= 0)
    {
        std::cout << "There are no potions to use.\n";
        return false;
    }

    bool isSuccess = false;
    ItemData usingItem(foundPotionItem->ID, foundPotionItem->Name, foundPotionItem->HealAmount, 1);
    RemoveItem(usingItem, isSuccess);
    if (!isSuccess)
    {
        std::cout << "Failed to use the potion.\n";
        return false;
    }

    std::cout << "Recover using a potion.\n";
    TakeHeal(usingItem.HealAmount);
    return true;
}

bool Player::AutoUsePotion()
{
    if (40 < mHP)
    {
        return false;
    }

    return UsePotion();
}

void Player::AddItem(const ItemData &item)
{
    if (item.count < 0)
    {
        return;
    }

    for (ItemData &temp : mInventory)
    {
        if (temp.ID == item.ID)
        {
            temp.count += item.count;
            return;
        }
    }
    mInventory.push_back(item);
}

void Player::RemoveItem(const ItemData &item, bool &isSuccessOut)
{
    isSuccessOut = false;
    size_t foundIdx = -1;
    for (size_t ii = 0; ii < mInventory.size(); ++ii)
    {
        if (mInventory[ii].ID != item.ID)
        {
            continue;
        }

        foundIdx = ii;
        if (item.count <= mInventory[ii].count)
        {
            mInventory[ii].count -= item.count;

            isSuccessOut = true;
        }

        break;
    }

    if (isSuccessOut && mInventory[foundIdx].count == 0)
    {
        mInventory.erase(mInventory.begin() + foundIdx);
    }

    return;
}
