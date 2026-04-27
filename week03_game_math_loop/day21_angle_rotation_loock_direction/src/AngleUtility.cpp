#include "AngleUtility.h"

#include <cmath>

/*
2PI radian = 360 degree

radian = degree * PI / 180;
degree = radian * 180 / PI;

atan2(y, x) = radian
x = cos(radian)
y = sin(radian)
*/

namespace
{
    // 3.14159265358979323846
    constexpr float PI = 3.1415926535f;
}

float DegreesToRadian(float degree)
{
    return degree * PI / 180.f;
}

float RadiansToDegree(float radian)
{
    return radian * 180.f / PI;
}

float GetAngleDegree(const Vector2 &dir)
{
    if (dir.Length() <= 1e-4f)
    {
        return 0.0f;
    }
    return RadiansToDegree(std::atan2(dir.Y, dir.X));
}

float GetAngleRadian(const Vector2 &dir)
{
    if (dir.Length() <= 1e-4f)
    {
        return 0.0f;
    }
    return std::atan2(dir.Y, dir.X);
}

Vector2 MakeDirectionFromDegree(float degree)
{
    float radian = DegreesToRadian(degree);
    return Vector2(std::cos(radian), std::sin(radian));
}

Vector2 MakeDirectionFromRadian(float radian)
{
    return Vector2(std::cos(radian), std::sin(radian));
}