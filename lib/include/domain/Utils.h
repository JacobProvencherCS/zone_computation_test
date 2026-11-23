/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_UTILS_H
#define ZONE_COMPUTATION_TEST_UTILS_H


#include <optional>
#include <raylib.h>
#include <vector>

#include "Point.h"


namespace Collarobotion
{
    inline float k_facteurMultiplicatif = 2.0f;

    // TODO `view` constants...
    inline int k_screenwidth = 1920;
    inline int k_screenheight = 1080;
    inline float k_offsetX = static_cast<float>(k_screenwidth) / 2.0f - 150.0f;
    inline float k_offsetY = static_cast<float>(k_screenheight) / 2.0f + 50.0f;
    inline float k_scale = 80.0f;
    inline float k_grabRadius{1.0f};
    inline int k_dotRadius{6};

    inline Color k_humanColor{BLUE};
    inline Color k_robotSurRailColor{BLACK};

    Vector2 worldToScreen(const Point &p_point);
    Vector2 worldToScreen(float wx, float wy);

    Vector2 screenToWorld(const Point &p_point);
    Vector2 screenToWorld(float sx, float sy);

    std::optional<std::pair<float, float> > intersect(const std::pair<Point, Point> &p_segment,
                                                      const std::pair<Point, float> &p_circle);
    std::vector<std::pair<float, float> > mergeIntervals(std::vector<std::pair<float, float> > p_zones);

    bool isCollision(const Point &p_delta, float p_grabRadius);
}

#endif //ZONE_COMPUTATION_TEST_UTILS_H
