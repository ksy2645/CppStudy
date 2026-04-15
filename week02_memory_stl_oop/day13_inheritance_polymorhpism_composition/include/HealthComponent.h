#pragma once

#include <cstdint>

class HealthComponent
{
public:
    HealthComponent(int64_t hp);

    void TakeDamage(int64_t damage);
    void PrintStatus() const;

private:
    int64_t mHP;
};