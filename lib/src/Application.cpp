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
                DrawCircleV(humansPosToScreen, static_cast<float>(m_dotRadius), humanColor);
                DrawText("human",
                         static_cast<int>(humansPosToScreen.x) + 10,
                         static_cast<int>(humansPosToScreen.y) - 10,
                         18,
                         humanColor);

                DrawCircleLines(static_cast<int>(humansPosToScreen.x),
                                static_cast<int>(humansPosToScreen.y),
                                rHuman * m_scale,
                                RED);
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
            DrawCircleV(p1ToScreen, static_cast<float>(m_dotRadius), railColor);
            DrawCircleV(p2ToScreen, static_cast<float>(m_dotRadius), railColor);
            DrawText("p1", static_cast<int>(p1ToScreen.x) + 10, static_cast<int>(p1ToScreen.y) - 10, 18, railColor);
            DrawText("p2", static_cast<int>(p2ToScreen.x) + 10, static_cast<int>(p2ToScreen.y) - 10, 18, railColor);
        }
    }

    void Application::drawIntersectionPoints() const
    {
        for (auto &rail: m_rails)
        {
            for (const auto colors = {Red, Yellow}; const auto color: colors)
            {
                auto intersectionPoints = getAllIntersectionPoints(rail, color);
                for (const auto &interval: merge2dIntervals(intersectionPoints))
                    for (const auto &[x, y]: interval)
                    {
                        const Vector2 pointToScreen{worldToScreen(x, y)};
                        DrawCircleV(pointToScreen, static_cast<float>(m_dotRadius),
                                    color == Red ? RED : YELLOW);
                    }
            }
        }
    }

    std::vector<Vector2> Application::getCircleSegmentIntersectionPoints(
        const std::unique_ptr<Rail> &p_rail,
        const std::unique_ptr<Human> &p_human,
        const ZoneColor p_color,
        const bool p_inclurePortee
    ) const
    {
        std::vector<Vector2> result;

        const Point c{p_human->pos.x, p_human->pos.y};
        const Point p1{p_rail->p1.x, p_rail->p1.y};
        const Point p2{p_rail->p2.x, p_rail->p2.y};
        const float r{
            p_human->speed * p_rail->robot->tempsArret * (p_color == Red ? 1 : m_facteurMultiplicatif) // distance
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

    std::vector<std::vector<Vector2> > Application::getAllIntersectionPoints(
        const std::unique_ptr<Rail> &p_rail, const ZoneColor p_color) const
    {
        std::vector<std::vector<Vector2> > result;
        for (const auto &human: m_humans)
        {
            result.push_back(getCircleSegmentIntersectionPoints(p_rail, human, p_color, false));
        }
        return result;
    }

    std::vector<std::vector<float> > Application::merge1dIntervals(std::vector<std::vector<float> > p_intervals)
    {
        // front()/back() on an empty vector is UB, so drop malformed intervals
        std::erase_if(p_intervals, [](const auto &interval) { return interval.size() < 2; });

        if (p_intervals.empty()) return {};

        std::ranges::sort(p_intervals); // lexicographic: by start, then by end

        std::vector<std::vector<float> > result;
        result.push_back(p_intervals.front());

        for (std::size_t i = 1; i < p_intervals.size(); ++i)
        {
            auto &last = result.back();

            if (const auto &current = p_intervals[i]; current.front() <= last.back()) // overlaps or touches
                last.back() = std::max(last.back(), current.back());
            else
                result.push_back(current); // is a separate interval
        }

        return result;
    }

    std::vector<std::vector<Vector2> > Application::merge2dIntervals(
        std::vector<std::vector<Vector2> > &p_intervals)
    {
        auto lexLess = [](const Vector2 &a, const Vector2 &b)
        {
            return a.x < b.x || (a.x == b.x && a.y < b.y);
        };

        // Normalize so start <= end
        for (auto &interval: p_intervals)
            if (lexLess(interval.back(), interval.front())) std::swap(interval.front(), interval.back());


        const auto [x, y] = p_intervals.front().front();
        const float theta = std::atan2(p_intervals.front().back().y - y,
                                       p_intervals.front().back().x - x);
        const Eigen::Matrix2d rot{
            {std::cos(theta), std::sin(theta)},
            {-std::sin(theta), std::cos(theta)}
        };

        for (auto &interval: p_intervals)
        {
            interval.front().x -= x;
            interval.front().y -= y;
            interval.back().x -= x;
            interval.back().y -= y;
        }

        std::vector<std::vector<Eigen::Vector2d> > eigenIntervals;
        eigenIntervals.reserve(p_intervals.size());

        std::ranges::transform(
            p_intervals,
            std::back_inserter(eigenIntervals),
            [](const std::vector<Vector2> &interval)
            {
                return std::vector{
                    Eigen::Vector2d(interval.front().x, interval.front().y),
                    Eigen::Vector2d(interval.back().x, interval.back().y)
                };
            }
        );

        for (auto &interval: eigenIntervals)
        {
            interval.front() = rot * interval.front();
            interval.back() = rot * interval.back();
        }

        std::vector<std::vector<float> > intervals_1d;
        intervals_1d.reserve(eigenIntervals.size());

        std::ranges::transform(
            eigenIntervals,
            std::back_inserter(intervals_1d),
            [](const std::vector<Eigen::Vector2d> &eigenInterval)
            {
                return std::vector{
                    static_cast<float>(eigenInterval.front().x()),
                    static_cast<float>(eigenInterval.back().x())
                };
            }
        );

        intervals_1d = merge1dIntervals(intervals_1d);

        eigenIntervals.clear();
        std::ranges::transform(
            intervals_1d,
            std::back_inserter(eigenIntervals),
            [](const std::vector<float> &interval_1d)
            {
                return std::vector{
                    Eigen::Vector2d(interval_1d.front(), 0.0),
                    Eigen::Vector2d(interval_1d.back(), 0.0)
                };
            }
        );

        for (auto &interval: eigenIntervals)
        {
            interval.front() = rot.transpose() * interval.front();
            interval.back() = rot.transpose() * interval.back();
        }

        p_intervals.clear();
        std::ranges::transform(
            eigenIntervals,
            std::back_inserter(p_intervals),
            [](const std::vector<Eigen::Vector2d> &eigenInterval)
            {
                return std::vector{
                    Vector2{
                        static_cast<float>(eigenInterval.front().x()),
                        static_cast<float>(eigenInterval.front().y())
                    },
                    Vector2{
                        static_cast<float>(eigenInterval.back().x()),
                        static_cast<float>(eigenInterval.back().y())
                    }
                };
            }
        );

        for (auto &interval: p_intervals)
        {
            interval.front().x += x;
            interval.front().y += y;
            interval.back().x += x;
            interval.back().y += y;
        }

        return p_intervals;
    }
}
