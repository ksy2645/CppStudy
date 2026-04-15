#include <iostream>

#include "Entity.h"

#include "HealthComponent.h"

Entity::Entity(const std::string &name)
    : mName(name)
{
}

void Entity::PrintName() const
{
    std::cout << "Name: " << mName << '\n';
}

void Entity::Act() const
{
    std::cout << "Entity Act" << '\n';
}

void Entity::PrintType() const
{
    std::cout << "Entity" << '\n';
}

Player::Player(const std::string &name)
    : Entity(name), mHPComponent(100)
{
}

void Player::Act() const
{
    std::cout << "Player attacks with sword." << '\n';
}

void Player::PrintType() const
{
    std::cout << "Player" << '\n';
}

void Player::PrintStatus() const
{
    PrintName();
    mHPComponent.PrintStatus();
}

void Player::TakeDamage(int64_t damage)
{
    mHPComponent.TakeDamage(damage);
}

Monster::Monster(const std::string &name)
    : Entity(name), mHPComponent(100)
{
}

void Monster::PrintType() const
{
    std::cout << "Monster" << '\n';
}

void Monster::Act() const
{
    std::cout << "Monster bites the enemy." << '\n';
}

NPC::NPC(const std::string &name)
    : Entity(name)
{
}

void NPC::PrintType() const
{
    std::cout << "NPC" << '\n';
}

void NPC::Act() const
{
    std::cout << "NPC starts conversation." << '\n';
}
