#include <raylib.h>
#include "ZoneSecurite.h"
#include <vector>
#include <cmath>

namespace Collarobotion
{
    void ZoneSecurite::drawSecurityZones()
    {
        for (auto &rail: m_rails)
        {
            if (!rail)
                continue;

            for (const auto color: {Yellow, Red}) // the color order is important : paint yellows, then reds !
            {
                std::vector<std::pair<float, float> > intervals;
                for (const auto &human: m_humans)
                    if (const auto interval = getCircleSegmentInterval(rail, human, color, true))
                        intervals.push_back(*interval);
                for (const auto &[tLo, tHi]: merge1dIntervals(std::move(intervals)))
                {
                    const auto &[fst, snd] = rail->getExtremityPositions();
                    const auto [p1x, p1y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), tLo),
                                                          std::lerp(fst.getY(), snd.getY(), tLo));
                    const auto [p2x, p2y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), tHi),
                                                          std::lerp(fst.getY(), snd.getY(), tHi));

                    const float dx = p2x - p1x;
                    const float dy = p2y - p1y;
                    const float length = std::sqrt(dx * dx + dy * dy);

                    if (length < 1e-4f)
                        continue;

                    const float angle = std::atan2(dy, dx) * (180.0f / PI);
                    constexpr float thickness = 40.0f;
                    const Rectangle rect{p1x, p1y, thickness, length};
                    constexpr Vector2 origin{thickness / 2.0f, 0.0f};

                    DrawRectanglePro(rect, origin, angle - 90.0f, color == Red ? RED : YELLOW);
                }
            }
            const auto &point = worldToScreen(rail->getPosition());
            DrawCircleV(point, static_cast<float>(m_dotRadius), BLACK);
        }
    }
}
