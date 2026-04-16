#pragma once

#include "Entity.h"

// simple attack, unique monster print act
class Monster : public Entity
{
public:
    Monster(const std::string &name, int64_t hp, int64_t maxHp, int64_t attackPower);

    void Act() override;
    void Attack(Entity &target) override;
};