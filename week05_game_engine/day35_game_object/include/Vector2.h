#pragma once

#include <iostream>
#include <cmath>

struct Vector2
{
    float X;
    float Y;

    Vector2() : X(0.f), Y(0.f) {}
    Vector2(float x, float y) : X(x), Y(y) {}

    // Vector2 &operator=(const Vector2 &other)
    // {
    //     if (this == &other)
    //     {
    //         return *this;
    //     }

    //     X = other.X;
    //     Y = other.Y;
    //     return *this;
    // }

    Vector2 &operator=(const Vector2 &other) = default;

    Vector2 &operator+=(const Vector2 &other)
    {
        X += other.X;
        Y += other.Y;
        return *this;
    }

    Vector2 operator+(const Vector2 &other) const
    {
        return Vector2(X + other.X, Y + other.Y);
    }

    Vector2 operator-(const Vector2 &other) const
    {
        return Vector2(X - other.X, Y - other.Y);
    }

    Vector2 operator*(float scalar) const
    {
        return Vector2(X * scalar, Y * scalar);
    }

    Vector2 Normalize() const
    {
        const float length = Length();
        if (length <= 1e-4f)
        {
            return Vector2();
        }

        return Vector2(X / length, Y / length);
    }

    float Length() const
    {
        return std::sqrt(X * X + Y * Y);
    }

    void PrintVector(const char *str) const
    {
        std::cout << str << ": (" << X << ", " << Y << ")\n";
    }
};