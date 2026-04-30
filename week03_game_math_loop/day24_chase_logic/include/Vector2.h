/*
Dot Product (Normalization is required before calculation)
A • B = x1*x2 + y1*y2

A • B -> 1; almost same direction
A • B -> 0; almost perpendicular direction
A • B -> -1; almost opposite direction
*/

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
    Vector2 operator*(float scalar) const;

    void PrintVector(const char *str) const;
    Vector2 Add(const Vector2 &other) const;
    Vector2 Subtract(const Vector2 &other) const;
    Vector2 Multiply(float scalar) const;
    Vector2 Normalize() const;
    float DotNormalized(const Vector2 &other) const;
    float Length() const;
    static float Distance(const Vector2 &a, const Vector2 &b);
    static float DistanceSquared(const Vector2 &a, const Vector2 &b);
};