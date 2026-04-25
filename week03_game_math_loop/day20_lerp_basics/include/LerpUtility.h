#pragma once

#include "Vector2.h"

float Lerp(float start, float end, float t);
float LerpClamped(float start, float end, float t);
Vector2 Lerp(const Vector2 &start, const Vector2 &end, float t);
Vector2 LerpClamped(const Vector2 &start, const Vector2 &end, float t);

float Clamp01(float t);