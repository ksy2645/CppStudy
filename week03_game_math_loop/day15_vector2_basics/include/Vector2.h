#pragma once

struct Vector2
{
    float X;
    float Y;

    Vector2();
    Vector2(float x, float y);
    Vector2 &operator=(const Vector2 &rhs);
    Vector2 operator-(const Vector2 &rhs) const;
    Vector2 operator+(const Vector2 &rhs) const;

    void PrintVector(const char *str) const;
    Vector2 Add(const Vector2 &other) const;
    Vector2 Subtract(const Vector2 &other) const;
    Vector2 Multiply(float scalar) const;
    float Length() const;
    Vector2 Normalize() const;
    static float Distance(const Vector2 &a, const Vector2 &b);
};