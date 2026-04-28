#include "CollisionUtility.h"

Circle::Circle(const Vector2 &center, float radius)
    : Center(center), Radius(radius)
{
    if (Radius < 0)
    {
        Radius = 0.f;
    }
}

AABB::AABB(const Vector2 &pointA, const Vector2 &pointB)
{
    // Vector2 min;
    // Vector2 max;
    if (pointA.X < pointB.X)
    {
        this->Min.X = pointA.X;
        this->Max.X = pointB.X;
    }
    else
    {
        this->Min.X = pointB.X;
        this->Max.X = pointA.X;
    }

    if (pointA.Y < pointB.Y)
    {
        this->Min.Y = pointA.Y;
        this->Max.Y = pointB.Y;
    }
    else
    {
        this->Min.Y = pointB.Y;
        this->Max.Y = pointA.Y;
    }

    // this->Min = min;
    // this->Max = max;
}

bool IsPointInsideCircle(const Vector2 &point, const Circle &circle)
{
    return Vector2::Distance(point, circle.Center) <= circle.Radius;
}

bool IsCircleOverlapping(const Circle &circleA, const Circle &circleB)
{
    float sumRadius = circleA.Radius + circleB.Radius;
    // return Vector2::Distance(circleA.Center, circleB.Center) <= (circleA.Radius + circleB.Radius);
    return Vector2::DistanceSquared(circleB.Center, circleA.Center) <= (sumRadius * sumRadius);
}

bool IsPointInsideAABB(const Vector2 &point, const AABB &box)
{
    return (box.Min.X <= point.X &&
            point.X <= box.Max.X &&
            box.Min.Y <= point.Y &&
            point.Y <= box.Max.Y);
}

bool IsAABBOverlapping(const AABB &boxA, const AABB &boxB)
{
    // a.min.x <= b.max.x
    // b.min.x <= a.max.x
    // a.min.y <= b.max.y
    // b.min.y <= a.max.y

    return (boxA.Min.X <= boxB.Max.X &&
            boxB.Min.X <= boxA.Max.X &&
            boxA.Min.Y <= boxB.Max.Y &&
            boxB.Min.Y <= boxA.Max.Y);
}
