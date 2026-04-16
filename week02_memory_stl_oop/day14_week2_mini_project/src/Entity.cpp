#include <iostream>

#include "Entity.h"

Entity::Entity(const std::string &name, int64_t hp, int64_t maxHp, int64_t attackPower, EntityType entityType)
    : mName(name), mHP(hp), mMaxHP(maxHp), mAttackPower(attackPower), mType(entityType)
{
    if (mMaxHP <= 0)
    {
        mMaxHP = 1;
    }

    if (mHP < 0)
    {
        mHP = 1;
    }

    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }

    if (mAttackPower < 0)
    {
        mAttackPower = 0;
    }
}

void Entity::PrintStatus() const
{
    std::cout << "[" << mName << "]'s status\n";
    std::cout << "HP: " << mHP << "/" << mMaxHP << '\n';
}

void Entity::TakeDamage(int64_t amount)
{
    if (amount < 0)
    {
        amount = 0;
    }

    mHP -= amount;
    if (mHP < 0)
    {
        mHP = 0;
    }
}

void Entity::TakeHeal(int64_t amount)
{
    if (amount < 0)
    {
        amount = 0;
    }

    mHP += amount;
    if (mMaxHP < mHP)
    {
        mHP = mMaxHP;
    }
}

bool Entity::IsDead() const
{
    return (mHP <= 0);
}

EntityType Entity::GetType() const
{
    return mType;
}

const std::string &Entity::GetName() const
{
    return mName;
}

void Entity::Attack(Entity &target)
{
    std::cout << "Cannot attack.\n";
}

void Entity::Act()
{
    std::cout << "Cannot Act.\n";
}
