#include <Eigen/Dense>
#include <algorithm>
#include <cmath>

#include "Application.h"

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

    Application::~Application()
    {
        CloseWindow();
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
            updateMovedEntities(mouse, getEntities());
            drawEntities();
        }
    }

    Vector2 Application::worldToScreen(const Point &p_point) const
    {
        return {m_offsetX + p_point.getX() * m_scale, m_offsetY - p_point.getY() * m_scale};
    }

    Vector2 Application::screenToWorld(const Point &p_point) const
    {
        return {(p_point.getX() - m_offsetX) / m_scale, (m_offsetY - p_point.getY()) / m_scale};
    }

    Vector2 Application::worldToScreen(const float wx, const float wy) const
    {
        return {m_offsetX + wx * m_scale, m_offsetY - wy * m_scale};
    }

    Vector2 Application::screenToWorld(const float sx, const float sy) const
    {
        return {(sx - m_offsetX) / m_scale, (m_offsetY - sy) / m_scale};
    }

    std::vector<Entity *> Application::getEntities() const
    {
        std::vector<Entity *> points{};

        for (auto &rail: m_rails)
        {
            points.push_back(rail.get());
        }

        for (auto &human: m_humans)
        {
            points.push_back(human.get());
        }

        return points;
    }

    void Application::addRail(std::unique_ptr<RobotSurRail> p_rail)
    {
        m_rails.push_back(std::move(p_rail));
    }

    void Application::addHuman(std::unique_ptr<Human> p_human)
    {
        m_humans.push_back(std::move(p_human));
    }

    void Application::updateMovedEntities(const Vector2 &p_mouse, const std::vector<Entity *> &p_entities)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            for (Entity *entity: p_entities)
                if (CheckCollisionPointCircle(p_mouse,
                                              worldToScreen(entity->getPosition()),
                                              m_grabRadius))
                {
                    m_draggedEntity = entity;
                    break;
                }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            m_draggedEntity = nullptr;

        if (m_draggedEntity != nullptr && IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            const auto [x, y] = screenToWorld(p_mouse.x, p_mouse.y);
            m_draggedEntity->setX(x);
            m_draggedEntity->setY(y);
        }
    }

    void Application::drawEntities() const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        drawRails();
        drawSecurityZones();
        drawHumans();

        EndDrawing();
    }

    void Application::drawHumans() const
    {
        constexpr auto humanColor{BLUE};
        for (auto &human: m_humans)
        {
            const Vector2 humansPosToScreen{worldToScreen(human->getPosition().getX(), human->getPosition().getY())};
            DrawCircleV(humansPosToScreen, static_cast<float>(m_dotRadius), humanColor);
            DrawText("human",
                     static_cast<int>(humansPosToScreen.x) + 10,
                     static_cast<int>(humansPosToScreen.y) - 10,
                     18,
                     humanColor);
        }
    }

    void Application::drawRails() const
    {
        constexpr auto railPointColor{BLACK};
        for (auto &rail: m_rails)
        {
            const auto &[fst, snd] = rail->getExtremityPositions();
            const Vector2 p1{worldToScreen(fst.getX(), fst.getY())};
            const Vector2 p2{worldToScreen(snd.getX(), snd.getY())};

            const float dx = p2.x - p1.x;
            const float dy = p2.y - p1.y;
            const float length = std::sqrt(dx * dx + dy * dy);
            const float angle = std::atan2(dy, dx) * (180.0f / PI);
            constexpr float thickness = 40.0f;
            const Rectangle rect{p1.x, p1.y, thickness, length};
            constexpr Vector2 origin{thickness / 2.0f, 0.0f};
            DrawRectanglePro(rect, origin, angle - 90.0f, GREEN);

            DrawCircleV(p1, static_cast<float>(m_dotRadius), railPointColor);
            DrawCircleV(p2, static_cast<float>(m_dotRadius), railPointColor);
        }
    }

    void Application::drawSecurityZones() const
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

    std::optional<std::pair<float, float> > Application::getCircleSegmentInterval(
        const std::unique_ptr<RobotSurRail> &p_rail,
        const std::unique_ptr<Human> &p_human,
        const ZoneColor p_color,
        const bool p_inclurePortee)
    const
    {
        const Point &c = p_human->getPosition();
        const auto &[p1, p2] = p_rail->getExtremityPositions();

        const float r{
            p_human->getSpeed() * p_rail->getTempsArret() * (p_color == Red ? 1 : m_facteurMultiplicatif) // distance
            +
            p_rail->getPortee() * static_cast<float>(p_inclurePortee) // portee du robot
        };

        const float Dx{p2.getX() - p1.getX()};
        const float Dy{p2.getY() - p1.getY()};
        const float Fx{p1.getX() - c.getX()};
        const float Fy{p1.getY() - c.getY()};

        const float A{Dx * Dx + Dy * Dy};

        if (A < 1e-9f) return std::nullopt;

        const float B{2 * (Fx * Dx + Fy * Dy)};
        const float C{Fx * Fx + Fy * Fy - r * r};

        const float discriminant{B * B - 4 * A * C};

        if (discriminant < 0) return std::nullopt;

        const float sq{std::sqrt(discriminant)};

        const float tLo{(-B - sq) / (2 * A)};
        const float tHi{(-B + sq) / (2 * A)};

        if (0.f > tHi || tLo > 1.f) return std::nullopt;

        return std::pair{std::max(tLo, 0.f), std::min(tHi, 1.f)};
    }

    std::vector<std::pair<float, float> > Application::merge1dIntervals(
        std::vector<std::pair<float, float> > p_intervals)
    {
        if (p_intervals.empty()) return {};

        // Sort intervals by starting boundary (tLo)
        std::ranges::sort(p_intervals, [](const auto &a, const auto &b) { return a.first < b.first; });

        std::vector<std::pair<float, float> > merged;
        merged.push_back(p_intervals.front());

        for (size_t i = 1; i < p_intervals.size(); ++i)
        {
            auto &[fst, snd] = merged.back();

            if (const auto &current = p_intervals[i]; current.first <= snd) // Overlaps or touches
                snd = std::max(snd, current.second);
            else
                merged.push_back(current);
        }

        return merged;
    }
}
