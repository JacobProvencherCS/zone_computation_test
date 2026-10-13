#include <algorithm>
#include <cmath>

#include "Application.h"

namespace Collarobotion
{
    Application::Application(int p_screenWidth, int p_screenHeight, float p_facteurMultiplicatif)
        : m_screenWidth(p_screenWidth),
          m_screenHeight(p_screenHeight),
          m_offsetX(static_cast<float>(m_screenWidth) / 2.0f - 150.0f),
          m_offsetY(static_cast<float>(m_screenHeight) / 2.0f + 50.0f),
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
            updateEntities(mouse);
            drawEntities();
        }
    }


    const std::vector<std::unique_ptr<Entity> > &Application::getEntities() const
    {
        return m_entities;
    }

    void Application::addEntity(std::unique_ptr<Entity> p_entity)
    {
        m_entities.push_back(std::move(p_entity));
    }

    void Application::updateEntities(const Vector2 &p_mouse)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            for (const auto &entity: m_entities)
                entity->update(p_mouse);
    }

    void Application::drawEntities() const
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (auto &entity: m_entities)
            entity->draw();

        EndDrawing();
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
            p_human->getSpeed() * p_rail->getTempsArret() * (p_color == Red ? 1.0f : m_facteurMultiplicatif)
            +
            p_rail->getPortee() * static_cast<float>(p_inclurePortee)
        };

        const float Dx{p2.getX() - p1.getX()};
        const float Dy{p2.getY() - p1.getY()};
        const float Fx{p1.getX() - c.getX()};
        const float Fy{p1.getY() - c.getY()};

        const float A{Dx * Dx + Dy * Dy};

        if (A < 1e-9f)
            return std::nullopt;

        const float B{2.0f * (Fx * Dx + Fy * Dy)};
        const float C{Fx * Fx + Fy * Fy - r * r};

        const float discriminant{B * B - 4.0f * A * C};

        if (discriminant < 0)
            return std::nullopt;

        const float sq{std::sqrt(discriminant)};

        const float tLo{(-B - sq) / (2.0f * A)};
        const float tHi{(-B + sq) / (2.0f * A)};

        if (0.f > tHi || tLo > 1.f)
            return std::nullopt;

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
