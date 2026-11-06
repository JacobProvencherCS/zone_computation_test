#include <cmath>

#include "view/EntityDrawerVisitor.h"
#include "domain/Human.h"
#include "domain/RobotSurRail.h"
#include "domain/Utils.h"


namespace Collarobotion
{
    void EntityDrawerVisitor::visit(const Human &p_human) const
    {
        const Vector2 humansPosToScreen{worldToScreen(p_human.getPosition().getX(), p_human.getPosition().getY())};
        DrawCircleV(humansPosToScreen, static_cast<float>(k_dotRadius), p_human.getColor());
        DrawText("human",
                 static_cast<int>(humansPosToScreen.x) + 10,
                 static_cast<int>(humansPosToScreen.y) - 10,
                 18,
                 p_human.getColor());
    }

    void EntityDrawerVisitor::visit(const RobotSurRail &p_robotSurRail) const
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

        DrawCircleV(p1, static_cast<float>(k_dotRadius), p_robotSurRail.getColor());
        DrawCircleV(p2, static_cast<float>(k_dotRadius), p_robotSurRail.getColor());

        for (ZoneColor color: {Yellow, Red})
            for (const auto &[tLo, tHi]: p_robotSurRail.getZones(color))
                ZoneSecurite{tLo, tHi, color}.draw(&p_robotSurRail); // TODO draw() method should not be in domain class

        DrawCircleV(worldToScreen(p_robotSurRail.getPosition()), static_cast<float>(k_dotRadius),
                    p_robotSurRail.getColor());


    }
}
