#pragma once

#include "Vector2.h"

struct Circle
{
    Circle(const Vector2 &center, float radius);
    Vector2 Center;
    float Radius;
};

struct AABB
{
    AABB(const Vector2 &pointA, const Vector2 &pointB);
    Vector2 Min;
    Vector2 Max;
};

bool IsPointInsideCircle(const Vector2 &point, const Circle &circle);
bool IsCircleOverlapping(const Circle &circleA, const Circle &circleB);
bool IsPointInsideAABB(const Vector2 &point, const AABB &box);
bool IsAABBOverlapping(const AABB &boxA, const AABB &boxB);