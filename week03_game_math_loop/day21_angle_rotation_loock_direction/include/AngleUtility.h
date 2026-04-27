#pragma once

#include "Vector2.h"

float DegreesToRadian(float degree);
float RadiansToDegree(float radian);

float GetAngleDegree(const Vector2 &dir);
float GetAngleRadian(const Vector2 &dir);
Vector2 MakeDirectionFromDegree(float degree);
Vector2 MakeDirectionFromRadian(float radian);