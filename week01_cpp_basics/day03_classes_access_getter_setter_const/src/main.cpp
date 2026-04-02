#include <iostream>
#include "character.h"

int main()
{
    Character character("KIM", 100, 20);
    character.PrintStatus();

    std::cout << "------------------------" << std::endl;
    std::cout << "character takes 30 damage." << std::endl;
    if (!character.CanAttack())
    {
        std::cout << "character can't attack." << std::endl;
    }
    else
    {
        character.TakeDamage(30);
    }
    character.PrintStatus();

    std::cout << "------------------------" << std::endl;
    std::cout << "character heals 20 HP." << std::endl;
    if (character.IsDead())
    {
        std::cout << "character is dead. can't heal." << std::endl;
    }
    else
    {
        character.Heal(20);
    }
    character.PrintStatus();

    return 0;
}