#pragma once

#include <cmath>

namespace MathUtility
{
    constexpr float EPSILON = 1e-4f;

    inline bool IsNearlyEqual(float a, float b, float epsilon = EPSILON)
    {
        return std::fabs(b - a) <= epsilon;
    }

    inline bool IsNearlyZero(float a, float epsilon = EPSILON)
    {
        return std::fabs(a) <= epsilon;
    }
}