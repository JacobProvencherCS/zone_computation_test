#include <algorithm>
#include <cmath>
#include "Application.h"

// todo : si deux zones rouges se chevauchent, comment les merge ensemble pour ne former qu'une seule zone definit par deux points seulement?
// todo : au fond, est-ce que le probleme se reduit a trouver comment reconnaitre lorsque deux zones se chevauchent?

// TODO : Write a function `isOverlapping` that accepts two coordinates and returns true if coordinates overlap, false otherwise.
// TODO : L'idee est que si les points overlappent, alors on utilisera les points de debut et fin {(p1), p2, p3, (p4)}

namespace Collarobotion
{
    Application::Application(const int p_screenWidth,
                             const int p_screenHeight,
                             const float p_facteurMultiplicatif) : m_screenWidth(p_screenWidth),
                                                                   m_screenHeight(p_screenHeight),
                                                                   m_facteurMultiplicatif(p_facteurMultiplicatif)
    {
        InitWindow(p_screenWidth, p_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    void Application::operator()()
    {
        showResults();
    }

    void Application::showResults()
    {
        while (!WindowShouldClose())
        {
            const Vector2 mouse{GetMousePosition()};
            std::vector points{getPoints()};
            updateMovedPoints(mouse, points);
            drawEntities();
        }
        CloseWindow();
    }

    Vector2 Application::worldToScreen(const float wx, const float wy) const
    {
        return {m_offsetX + wx * m_scale, m_offsetY - wy * m_scale};
    }

    Vector2 Application::screenToWorld(const float sx, const float sy) const
    {
        return {(sx - m_offsetX) / m_scale, (m_offsetY - sy) / m_scale};
    }

    std::vector<Point *> Application::getPoints() const
    {
        std::vector<Point *> points{};

        for (auto &rail: m_rails)
        {
            points.push_back(&rail->p1);
            points.push_back(&rail->p2);
        }
        for (auto &human: m_humans)
        {
            points.push_back(&human->pos);
        }

        return points;
    }

    void Application::addRail(std::unique_ptr<Rail> p_rail)
    {
        m_rails.push_back(std::move(p_rail));
    }

    void Application::addHuman(std::unique_ptr<Human> p_human)
    {
        m_humans.push_back(std::move(p_human));
    }

    void Application::updateMovedPoints(const Vector2 &p_mouse, const std::vector<Point *> &p_points)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (Point *p: p_points)
            {
                const Vector2 pointToScreen{worldToScreen(p->x, p->y)};
                if (CheckCollisionPointCircle(p_mouse, pointToScreen, m_grabRadius))
                {
                    m_draggedPoint = p;
                    break;
                }
            }
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            m_draggedPoint = nullptr;
        }
        if (m_draggedPoint != nullptr && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            const auto [x, y] = screenToWorld(p_mouse.x, p_mouse.y);
            m_draggedPoint->x = x;
            m_draggedPoint->y = y;
        }
    }

    void Application::drawEntities() const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        drawRails();
        drawIntersectionPoints();
        drawHumans();

        EndDrawing();
    }

    void Application::drawHumans() const
    {
        constexpr auto humanColor{ORANGE};
        for (auto &rail: m_rails)
            for (auto &human: m_humans)
            {
                const float rTotal = human->speed * rail->robot->tempsArret + rail->robot->portee;
                const float rHuman = human->speed * rail->robot->tempsArret;
                const Vector2 humansPosToScreen{worldToScreen(human->pos.x, human->pos.y)};
                DrawCircleV(humansPosToScreen, m_dotRadius, humanColor);
                DrawText("human",
                         static_cast<int>(humansPosToScreen.x) + 10,
                         static_cast<int>(humansPosToScreen.y) - 10,
                         18,
                         humanColor);

                DrawCircleLines(static_cast<int>(humansPosToScreen.x),
                                static_cast<int>(humansPosToScreen.y),
                                rHuman * m_scale,
                                RED);

                // DrawCircleLines(static_cast<int>(humansPosToScreen.x),
                //                 static_cast<int>(humansPosToScreen.y),
                //                 rTotal * m_scale,
                // BLUE);

                // DrawCircleLines(static_cast<int>(humansPosToScreen.x),
                //                 static_cast<int>(humansPosToScreen.y),
                //                 rHuman * m_scale * m_facteurMultiplicatif,
                //                 ORANGE);
            }
    }

    void Application::drawRails() const
    {
        constexpr auto railColor{BLUE};
        for (auto &rail: m_rails)
        {
            const Vector2 p1ToScreen{worldToScreen(rail->p1.x, rail->p1.y)};
            const Vector2 p2ToScreen{worldToScreen(rail->p2.x, rail->p2.y)};
            DrawLineEx(p1ToScreen, p2ToScreen, 4.0f, DARKBLUE);
            DrawCircleV(p1ToScreen, m_dotRadius, railColor);
            DrawCircleV(p2ToScreen, m_dotRadius, railColor);
            DrawText("p1", static_cast<int>(p1ToScreen.x) + 10, static_cast<int>(p1ToScreen.y) - 10, 18, railColor);
            DrawText("p2", static_cast<int>(p2ToScreen.x) + 10, static_cast<int>(p2ToScreen.y) - 10, 18, railColor);
        }
    }

    void Application::drawIntersectionPoints() const
    {
        for (auto &rail: m_rails)
            for (auto &human: m_humans)
            {
                // Red Points
                // todo : should display only points returned by merged2dIntervals(getCircleSegmentIntersectionPoints(rail, human, false, false) for all humans against rail))
                // todo : should display only points returned by merged2dIntervals(redZones = {{Vector2, Vector2}, {Vector2, Vector2}})
                // todo : I think getCircleSegmentIntersectionPoints should return std::pair<Vector2, Vector2>, right?
                // todo : should display only points returned by merged2dIntervals(redZones = {getCircleSegmentIntersectionPoints(...), getCircleSegmentIntersectionPoints(...)})
                for (const auto &[fst, snd]: getCircleSegmentIntersectionPoints(rail, human, false, false))
                {
                    const Vector2 pointToScreen{worldToScreen(fst, snd)};
                    DrawCircleV(pointToScreen, m_dotRadius, RED);
                    DrawText(TextFormat("(%.2f, %.2f)", fst, snd),
                             static_cast<int>(pointToScreen.x) + 10,
                             static_cast<int>(pointToScreen.y) + 10,
                             16,
                             MAROON);

                    // DrawCircleLines(static_cast<int>(pointToScreen.x),
                    //                 static_cast<int>(pointToScreen.y),
                    //                 rail->robot->portee * m_scale,
                    //                 RED);
                }

                // Yellow Points
                for (const auto &[fst, snd]: getCircleSegmentIntersectionPoints(rail, human, true, false))
                {
                    const Vector2 pointToScreen{worldToScreen(fst, snd)};
                    DrawCircleV(pointToScreen, m_dotRadius, YELLOW);
                    DrawText(TextFormat("(%.2f, %.2f)", fst, snd),
                             static_cast<int>(pointToScreen.x) + 10,
                             static_cast<int>(pointToScreen.y) + 10,
                             16,
                             MAROON);
                }
            }
    }

    std::vector<Vector2> Application::getCircleSegmentIntersectionPoints(const std::unique_ptr<Rail> &p_rail,
                                                                         const std::unique_ptr<Human> &p_human,
                                                                         const bool p_forYellowZone,
                                                                         const bool p_inclurePortee) const
    {
        std::vector<Vector2> result;

        const Point c{p_human->pos.x, p_human->pos.y};
        const Point p1{p_rail->p1.x, p_rail->p1.y};
        const Point p2{p_rail->p2.x, p_rail->p2.y};
        const float r{
            p_human->speed * p_rail->robot->tempsArret * (p_forYellowZone ? m_facteurMultiplicatif : 1) // distance
            +
            p_rail->robot->portee * static_cast<float>(p_inclurePortee) // portee du robot
        };

        const float Dx{p2.x - p1.x};
        const float Dy{p2.y - p1.y};
        const float Fx{p1.x - c.x};
        const float Fy{p1.y - c.y};

        const float A{Dx * Dx + Dy * Dy};
        const float B{2 * (Fx * Dx + Fy * Dy)};
        const float C{Fx * Fx + Fy * Fy - r * r};

        const float discriminant{B * B - 4 * A * C};

        if (discriminant < 0) return result;

        const float sq{std::sqrt(discriminant)};
        float t1{(-B + sq) / (2 * A)};
        float t2{(-B - sq) / (2 * A)};

        t1 = std::clamp(t1, 0.0f, 1.0f);
        t2 = std::clamp(t2, 0.0f, 1.0f);

        for (const float t: {t1, t2})
        {
            float x{Dx * t + p1.x};
            float y{Dy * t + p1.y};
            result.emplace_back(x, y);
        }

        return result;
    }
}
