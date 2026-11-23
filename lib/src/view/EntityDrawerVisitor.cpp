/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <cmath>

#include "view/EntityDrawerVisitor.h"
#include "domain/Utils.h"
#include "domain/IHumanReadOnly.h"
#include "domain/IRobotSurRailReadOnly.h"


namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_human
     */
    void EntityDrawerVisitor::visit(const IHumanReadOnly &p_human) const
    {
        const Vector2 humansPosToScreen{worldToScreen(p_human.getPosition().getX(), p_human.getPosition().getY())};
        DrawCircleV(humansPosToScreen, static_cast<float>(k_dotRadius), k_humanColor);
        DrawText("human",
                 static_cast<int>(humansPosToScreen.x) + 10,
                 static_cast<int>(humansPosToScreen.y) - 10,
                 18,
                 k_humanColor);
    }

    /**
     * @brief Une description trop cool.
     * @param p_robotSurRail
     */
    void EntityDrawerVisitor::visit(const IRobotSurRailReadOnly &p_robotSurRail) const
    {
        const auto &[fst, snd] = p_robotSurRail.getExtremityPositions();
        const Vector2 p1{worldToScreen(fst.getX(), fst.getY())};
        const Vector2 p2{worldToScreen(snd.getX(), snd.getY())};

        const float dx = p2.x - p1.x;
        const float dy = p2.y - p1.y;
        const float length = std::sqrt(dx * dx + dy * dy);
        const float angle = std::atan2(dy, dx) * (180.0f / PI);
        constexpr float thickness = 40.0f;
        const Rectangle rect{p1.x, p1.y, thickness, length};
        constexpr Vector2 origin{thickness / 2.0f, 0.0f};

        DrawRectanglePro(rect, origin, angle - 90.0f, GREEN); // default zone color is green

        DrawCircleV(p1, static_cast<float>(k_dotRadius), k_robotSurRailColor);
        DrawCircleV(p2, static_cast<float>(k_dotRadius), k_robotSurRailColor);

        _drawZones(p_robotSurRail);

        DrawCircleV(worldToScreen(p_robotSurRail.getPosition()), static_cast<float>(k_dotRadius), k_robotSurRailColor);
    }

    /**
     * @brief Une description trop cool.
     * @param p_robotSurRail
     */
    void EntityDrawerVisitor::_drawZones(const IRobotSurRailReadOnly &p_robotSurRail)
    {
        const auto &[fst, snd] = p_robotSurRail.getExtremityPositions();

        for (ZoneColor color: {Yellow, Red})
            for (const auto &zone: p_robotSurRail.getZones(color))
            {
                const float tLo = zone.getTLo();
                const float tHi = zone.getTHi();

                const auto [p1x, p1y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), tLo),
                                                      std::lerp(fst.getY(), snd.getY(), tLo));
                const auto [p2x, p2y] = worldToScreen(std::lerp(fst.getX(), snd.getX(), tHi),
                                                      std::lerp(fst.getY(), snd.getY(), tHi));

                const float dx = p2x - p1x;
                const float dy = p2y - p1y;
                const float length = std::sqrt(dx * dx + dy * dy);

                if (length < 1e-4f)
                    return;

                const float angle = std::atan2(dy, dx) * (180.0f / PI);
                constexpr float thickness = 40.0f;
                const Rectangle rect{p1x, p1y, thickness, length};
                constexpr Vector2 origin{thickness / 2.0f, 0.0f};

                DrawRectanglePro(rect, origin, angle - 90.0f, color == Red ? RED : YELLOW);
            }
    }
}
