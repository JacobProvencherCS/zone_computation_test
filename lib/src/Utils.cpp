#include <algorithm>
#include <cmath>
#include "Utils.h"

namespace Collarobotion
{
    Vector2 worldToScreen(const Point &p_point, const float offsetX, const float offsetY, const float scale)
    {
        return {offsetX + p_point.getX() * scale, offsetY - p_point.getY() * scale};
    }

    Vector2 screenToWorld(const Point &p_point, const float offsetX, const float offsetY, const float scale)
    {
        return {(p_point.getX() - offsetX) / scale, (offsetY - p_point.getY()) / scale};
    }

    Vector2 worldToScreen(const float wx, const float wy, const float offsetX, const float offsetY, const float scale)
    {
        return {offsetX + wx * scale, offsetY - wy * scale};
    }

    Vector2 screenToWorld(const float sx, const float sy, const float offsetX, const float offsetY, const float scale)
    {
        return {(sx - offsetX) / scale, (offsetY - sy) / scale};
    }


    std::optional<ZoneSecurite> getCircleSegmentInterval(
        const std::unique_ptr<RobotSurRail> &p_rail,
        const std::unique_ptr<Human> &p_human,
        const ZoneColor p_color,
        const bool p_inclurePortee
    )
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

        return {std::clamp(tLo, 0.f, 1.f), std::clamp(tHi, 0.f, 1.f), p_color};
    }

    std::vector<ZoneSecurite> merge1dIntervals(std::vector<ZoneSecurite> p_intervals)
    {
        if (p_intervals.empty())
            return {};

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
