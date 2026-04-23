#pragma once
#include <string>
#include <cstdint>
enum class EMonsterState
{
    None,
    Idle,
    Move,
    Attack,
    Recover,
    Dead
};

class Monster
{
public:
    Monster(const std::string &name, uint32_t hp);
    void Update(float deltaTime, float distanceToPlayer);
    bool CanAttack() const;
    void StartAttackCooldown();
    void PrintStatus() const;
    void TakeDamage(uint32_t amount);
    void UpdateCoolDown(float deltaTime);
    void UpdateState(float distanceToPlayer);
    EMonsterState GetState() const;
    void Act();

private:
    std::string mName;
    uint32_t mHP;
    EMonsterState mState;
    float mSightRange;
    float mAttackRange;

    float mAttackCooltime;
    float mAttackCooltimeRemain;
};

inline const char *ToString(EMonsterState state)
{
    switch (state)
    {
    case EMonsterState::Idle:
        return "Idle";
        break;
    case EMonsterState::Move:
        return "Move";
        break;
    case EMonsterState::Attack:
        return "Attack";
        break;
    case EMonsterState::Recover:
        return "Recover";
        break;
    case EMonsterState::Dead:
        return "Dead";
        break;
    default:
        return "None";
        break;
    }
    return "None";
}