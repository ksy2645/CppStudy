#pragma once

#include <cstdint>
#include <string>

#include "HealthComponent.h"

// class HealthComponent;

class Entity
{
public:
    Entity(const std::string &name);
    virtual ~Entity() = default;
    void PrintName() const;
    virtual void Act() const;
    virtual void PrintType() const;

private:
    std::string mName;
};

class Player : public Entity
{
public:
    Player(const std::string &name);
    void Act() const override;
    void PrintType() const override;
    void PrintStatus() const;
    void TakeDamage(int64_t damage);

private:
    HealthComponent mHPComponent;
};

class Monster : public Entity
{
public:
    Monster(const std::string &name);
    void PrintType() const override;
    void Act() const override;

private:
    HealthComponent mHPComponent;
};

class NPC : public Entity
{
public:
    NPC(const std::string &name);
    void PrintType() const override;
    void Act() const override;
};