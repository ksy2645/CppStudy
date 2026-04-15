#include <iostream>
#include <vector>
#include <memory>

#include "Entity.h"

void TestPolymorphInRef()
{
    std::cout << "### TestPolymorphInPlainRef ###" << '\n';
    Player player("kim");
    Monster monster("goblin");
    NPC npc("merchant");

    Entity &playerRef = player;
    Entity &monsterRef = monster;
    Entity &npcRef = npc;
    playerRef.PrintName();
    playerRef.Act();
    monsterRef.PrintName();
    monsterRef.Act();
    npcRef.PrintName();
    npcRef.Act();

    if (Player *playerPtr = dynamic_cast<Player *>(&playerRef))
    {
        playerPtr->PrintStatus();
        playerPtr->TakeDamage(10);
        playerPtr->PrintStatus();
    }
}

void TestPolymorphBadMethod()
{
    std::cout << "### TestPolymorphBadMethod ###" << '\n';
    std::vector<Entity> entities;
    entities.emplace_back(Player("kim"));
    entities.emplace_back(Monster("goblin"));
    entities.emplace_back(NPC("merchant"));
    // If you do this, it will be sliced ​​into Entities.
    for (const auto &entity : entities)
    {
        entity.PrintName();
        entity.Act();
    }
}

void TestPolymorphInPointer()
{
    std::cout << "### TestPolymorphInPointer ###" << '\n';
    std::vector<std::unique_ptr<Entity>> entities;
    entities.emplace_back(std::make_unique<Player>("kim"));
    entities.emplace_back(std::make_unique<Monster>("goblin"));
    entities.emplace_back(std::make_unique<NPC>("merchant"));

    for (const auto &entity : entities)
    {
        entity->PrintName();
        entity->PrintType();
        entity->Act();
    }
}

int main()
{
    TestPolymorphInRef();
    std::cout << '\n';
    TestPolymorphBadMethod();
    std::cout << '\n';
    TestPolymorphInPointer();
    return 0;
}