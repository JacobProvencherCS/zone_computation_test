#include <raylib.h>
#include "ZoneSecurite.h"
#include <cmath>
#include "Scene.h"
#include "Utils.h"

namespace Collarobotion
{
    ZoneSecurite::ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color) : m_tLo(p_tLo),
        m_tHi(p_tHi), m_color(p_color) {}

    ZoneSecurite::~ZoneSecurite() = default;

    void ZoneSecurite::draw(const RobotSurRail *p_robotSurRail) const
    {
        const auto &[fst, snd] = p_robotSurRail->getExtremityPositions();
        const auto [p1x, p1y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), m_tLo),
                                              std::lerp(fst.getY(), snd.getY(), m_tLo));
        const auto [p2x, p2y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), m_tHi),
                                              std::lerp(fst.getY(), snd.getY(), m_tHi));

        const float dx = p2x - p1x;
        const float dy = p2y - p1y;
        const float length = std::sqrt(dx * dx + dy * dy);

        if (length < 1e-4f)
            continue;

        const float angle = std::atan2(dy, dx) * (180.0f / PI);
        constexpr float thickness = 40.0f;
        const Rectangle rect{p1x, p1y, thickness, length};
        constexpr Vector2 origin{thickness / 2.0f, 0.0f};

        DrawRectanglePro(rect, origin, angle - 90.0f, m_color == Red ? RED : YELLOW);

        const auto &point = worldToScreen(p_robotSurRail->getPosition());
        DrawCircleV(point, static_cast<float>(m_dotRadius), BLACK);
    }
}
