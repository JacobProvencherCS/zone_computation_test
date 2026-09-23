#include "Application.h"

/* todo : implement all methods (using what I already handwritten) */

namespace Collarobotion
{
    Application::Application(const int p_screenWidth, const int p_screenHeight) : m_screenWidth(p_screenWidth),
        m_screenHeight(p_screenHeight)
    {
        InitWindow(p_screenWidth, p_screenHeight, "Zone de danger - segment robot / cercle humain");
        SetTargetFPS(60);
    }

    void Application::operator()() const {}

    void Application::showResults() const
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

    Vector2 Application::worldToScreen(float wx, float wy, float scale, float offsetX, float offsetY) const
    {
        return {1, 2};
    }

    Vector2 Application::screenToWorld(float sx, float sy, float scale, float offsetX, float offsetY) const
    {
        return {1, 2};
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

    void Application::updateMovedPoints(const Vector2 &p_mouse, const std::vector<Point *>& p_points) const
    {
        for (Point *p: p_points)
        {
            const Vector2 pointToScreen{worldToScreen(p->x, p->y, m_scale, m_offsetX, m_offsetY)};
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointCircle(p_mouse, pointToScreen, m_grabRadius))
                {
                    const auto [x, y] = screenToWorld(p_mouse.x, p_mouse.y, m_scale, m_offsetX, m_offsetY);
                    p->x = x;
                    p->y = y;
                }
            }
        }
    }

    void Application::drawEntities() const {}

    void Application::drawHumans() const {}

    void Application::drawRails() const {}

    void Application::drawIntersectionPoints() const {}
}
