#pragma once

class Vector2;

float MoveWithoutDeltaTime(float startPosition, float speed, int frameCount);
float MoveWithDeltaTime(float startPosition, float speed, int frameCount, float deltaTime);
Vector2 MoveWithoutDeltaTime(const Vector2 &startPosition, const Vector2 &direction, float speed, int frameCount);
Vector2 MoveWithDeltaTime(const Vector2 &startPosition, const Vector2 &direction, float speed, int frameCount, float deltaTime);
