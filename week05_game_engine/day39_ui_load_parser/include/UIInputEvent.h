#pragma once

#include <cstdint>
#include "Vector2.h"

enum class EMouseButton
{
    Left,
    Right,
    Middle
};

struct MouseEvent
{
    Vector2 ScreenPosition;
    EMouseButton Button = EMouseButton::Left;
};