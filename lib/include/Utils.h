#ifndef ZONE_COMPUTATION_TEST_UTILS_H
#define ZONE_COMPUTATION_TEST_UTILS_H


#include <raylib.h>
#include "Point.h"

namespace Collarobotion
{
    Vector2 worldToScreen(const Point &p_point);
    Vector2 screenToWorld(const Point &p_point);
    Vector2 worldToScreen(float wx, float wy);
    Vector2 screenToWorld(float sx, float sy);
}

#endif //ZONE_COMPUTATION_TEST_UTILS_H
