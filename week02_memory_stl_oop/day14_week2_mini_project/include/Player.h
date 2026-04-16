#pragma once

#include <vector>
#include "Entity.h"

struct ItemData;

// has inventory, can use potion, unique player act
class Player : public Entity
{
public:
    Player(const std::string &name, int64_t hp, int64_t maxHp, int64_t attackPower);

    void Act() override;
    void Attack(Entity &target) override;

    bool UsePotion();
    bool AutoUsePotion();
    void AddItem(const ItemData &item);
    void RemoveItem(const ItemData &item, bool &isSuccessOut);

private:
    std::vector<ItemData> mInventory;
};
