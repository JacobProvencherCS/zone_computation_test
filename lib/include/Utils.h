#ifndef ZONE_COMPUTATION_TEST_UTILS_H
#define ZONE_COMPUTATION_TEST_UTILS_H


#include <optional>
#include <raylib.h>
#include <vector>

#include "Point.h"


namespace Collarobotion
{
    inline int SCREENWIDTH = 1280;
    inline int SCREENHEIGHT = 720;
    inline float OFFSET_X = static_cast<float>(SCREENWIDTH) / 2.0f - 150.0f;
    inline float OFFSET_Y = static_cast<float>(SCREENHEIGHT) / 2.0f + 50.0f;
    inline float SCALE = 80.0f;
    inline float FACTEUR_MULTIPLICATIF = 2.0f;

    Vector2 worldToScreen(const Point &p_point);
    Vector2 screenToWorld(const Point &p_point);

    Vector2 worldToScreen(float wx, float wy);
    Vector2 screenToWorld(float sx, float sy);

    std::optional<std::pair<float, float> > getCircleSegmentInterval(
        const std::pair<Point, Point> &p_segment,
        const std::pair<Point, float> &p_circle
    );
    std::vector<std::pair<float, float> > merge1dIntervals(const std::vector<std::pair<float, float> > &p_zones);
}

#endif //ZONE_COMPUTATION_TEST_UTILS_H
