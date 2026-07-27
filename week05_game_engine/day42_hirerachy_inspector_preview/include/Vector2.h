#pragma once

#include <string>

struct Vector2
{
    float X;
    float Y;

    Vector2(float x = 0.f, float y = 0.f) : X(x), Y(y) {};

    Vector2 operator+(const Vector2 &other) const
    {
        return Vector2(X + other.X, Y + other.Y);
    }

    bool operator==(const Vector2 &other) const
    {
        return (X == other.X && Y == other.Y);
    }

    std::string GetStatus() const
    {
        return std::string("(" + std::to_string(X) + ", " + std::to_string(Y) + ")");
    }
};