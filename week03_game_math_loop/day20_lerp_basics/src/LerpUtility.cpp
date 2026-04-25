#include "LerpUtility.h"

// #include <iostream>

#include "Vector2.h"

float Lerp(float start, float end, float t)
{
    // if (t < 0.f || 1.f < t)
    // {
    //     std::cout << "Invalid t value. (0.f <= t <= 1.f)\n";
    //     return start;
    // }
    return start + ((end - start) * t);
}

float LerpClamped(float start, float end, float t)
{
    return Lerp(start, end, Clamp01(t));
}

Vector2 Lerp(const Vector2 &start, const Vector2 &end, float t)
{
    // if (t < 0.f || 1.f < t)
    // {
    //     std::cout << "Invalid t value. (0.f <= t <= 1.f)\n";
    //     return start;
    // }

    return start + ((end - start) * t);
}

Vector2 LerpClamped(const Vector2 &start, const Vector2 &end, float t)
{
    return Lerp(start, end, Clamp01(t));
}

float Clamp01(float t)
{
    if (t < 0.f)
    {
        return 0.0f;
    }

    if (1.f < t)
    {
        return 1.f;
    }

    return t;
}
