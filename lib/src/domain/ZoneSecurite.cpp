#include <raylib.h>
#include <cmath>

#include "domain/ZoneSecurite.h"
#include "domain/RobotSurRail.h"
#include "domain/Scene.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    ZoneSecurite::ZoneSecurite(const float &p_tLo, const float &p_tHi, const ZoneColor &p_color) : m_tLo(p_tLo),
        m_tHi(p_tHi), m_color(p_color) {}

    ZoneSecurite::~ZoneSecurite() = default;

    // // TODO draw() method should not be in domain class
    // void ZoneSecurite::draw(const RobotSurRail *p_robotSurRail) const
    // {
    //     const auto &[fst, snd] = p_robotSurRail->getExtremityPositions();
    //     const auto [p1x, p1y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), m_tLo),
    //                                           std::lerp(fst.getY(), snd.getY(), m_tLo));
    //     const auto [p2x, p2y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), m_tHi),
    //                                           std::lerp(fst.getY(), snd.getY(), m_tHi));
    //
    //     const float dx = p2x - p1x;
    //     const float dy = p2y - p1y;
    //     const float length = std::sqrt(dx * dx + dy * dy);
    //
    //     if (length < 1e-4f)
    //         return;
    //
    //     const float angle = std::atan2(dy, dx) * (180.0f / PI);
    //     constexpr float thickness = 40.0f;
    //     const Rectangle rect{p1x, p1y, thickness, length};
    //     constexpr Vector2 origin{thickness / 2.0f, 0.0f};
    //
    //     DrawRectanglePro(rect, origin, angle - 90.0f, getZoneColor() == Red ? RED : YELLOW);
    // }

    float ZoneSecurite::getTLo() const
    {
        return m_tLo;
    }

    float ZoneSecurite::getTHi() const
    {
        return m_tHi;
    }

    ZoneColor ZoneSecurite::getZoneColor() const
    {
        return m_color;
    }

    void ZoneSecurite::setTHi(const float p_tHi)
    {
        m_tHi = p_tHi;

        if (m_tHi < m_tLo)
            std::swap(m_tHi, m_tLo);
    }

    void ZoneSecurite::setTLo(const float p_tLo)
    {
        m_tLo = p_tLo;

        if (m_tHi < m_tLo)
            std::swap(m_tHi, m_tLo);
    }
}
