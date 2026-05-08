#include <iostream>

#include <cmath>

#include "Vector2.h"

Vector2::Vector2()
    : X(0.0f), Y(0.0f)
{
}

Vector2::Vector2(float x, float y)
    : X(x), Y(y)
{
}

Vector2 &Vector2::operator=(const Vector2 &rhs)
{
    if (this == &rhs)
    {
        return *this;
    }

    X = rhs.X;
    Y = rhs.Y;
    return *this;
}

Vector2 Vector2::operator-(const Vector2 &rhs) const
{
    return Subtract(rhs);
}

Vector2 Vector2::operator+(const Vector2 &rhs) const
{
    return Add(rhs);
}

Vector2 Vector2::operator*(float scalar) const
{
    return Multiply(scalar);
}

void Vector2::PrintVector(const char *str) const
{
    std::cout << str << ": (" << X << ", " << Y << ")\n";
}

Vector2 Vector2::Add(const Vector2 &other) const
{
    return Vector2(X + other.X, Y + other.Y);
}

Vector2 Vector2::Subtract(const Vector2 &other) const
{
    return Vector2(X - other.X, Y - other.Y);
}

Vector2 Vector2::Multiply(float scalar) const
{
    return Vector2(X * scalar, Y * scalar);
}

float Vector2::Length() const
{
    return std::sqrt(X * X + Y * Y);
}

Vector2 Vector2::Normalize() const
{
    float length = Length();
    if (length <= 1e-4f)
    {
        return Vector2();
    }

    // if (!isfinite(X / length) || !isfinite(Y / length))
    // {
    //     std::cout << "isfinite false\n";
    // }

    return Vector2(X / length, Y / length);
}

float Vector2::Distance(const Vector2 &a, const Vector2 &b)
{
    // Vector2 disVec = b;
    // disVec = disVec.Subtract(a);
    return b.Subtract(a).Length();
}

float Vector2::DistanceSquared(const Vector2 &a, const Vector2 &b)
{
    Vector2 delta = b - a;
    return delta.X * delta.X + delta.Y * delta.Y;
}

float Vector2::DotNormalized(const Vector2 &other) const
{
    Vector2 thisVecNorm = Normalize();
    Vector2 targetVectNorm = other.Normalize();

    return thisVecNorm.X * targetVectNorm.X + thisVecNorm.Y * targetVectNorm.Y;
}
