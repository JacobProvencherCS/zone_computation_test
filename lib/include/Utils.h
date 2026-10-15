#ifndef ZONE_COMPUTATION_TEST_UTILS_H
#define ZONE_COMPUTATION_TEST_UTILS_H


#include <raylib.h>
#include "Point.h"
#include <optional>
#include <vector>
#include <memory>
#include "Human.h"
#include "RobotSurRail.h"

namespace Collarobotion
{
    Vector2 worldToScreen(const Point &p_point, float offsetX, float offsetY, float scale);
    Vector2 screenToWorld(const Point &p_point, float offsetX, float offsetY, float scale);
    Vector2 worldToScreen(float wx, float wy, float offsetX, float offsetY, float scale);
    Vector2 screenToWorld(float sx, float sy, float offsetX, float offsetY, float scale);

    [[nodiscard]] std::optional<ZoneSecurite> getCircleSegmentInterval(
        const std::unique_ptr<RobotSurRail> &p_rail,
        const std::unique_ptr<Human> &p_human,
        ZoneColor p_color,
        bool p_inclurePortee
    );
    std::vector<ZoneSecurite> merge1dIntervals(std::vector<ZoneSecurite> p_intervals);
}

#endif //ZONE_COMPUTATION_TEST_UTILS_H
