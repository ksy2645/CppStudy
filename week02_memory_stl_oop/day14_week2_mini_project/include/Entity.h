#pragma once

#include <string>
#include <cstdint>

enum class EntityType : uint8_t
{
    None = 0,
    Player,
    Monster
};

class Entity
{
public:
    Entity(const std::string &name, int64_t hp, int64_t maxHp, int64_t attackPower, EntityType entityType);
    virtual ~Entity() = default;

    void PrintStatus() const;
    void TakeDamage(int64_t amount);
    void TakeHeal(int64_t amount);
    bool IsDead() const;
    EntityType GetType() const;
    const std::string &GetName() const;

    virtual void Attack(Entity &target);
    virtual void Act();

protected:
    std::string mName;
    int64_t mHP;
    int64_t mMaxHP;
    int64_t mAttackPower;
    const EntityType mType;
};
