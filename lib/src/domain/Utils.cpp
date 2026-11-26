/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include <algorithm>
#include <cmath>

#include "domain/Utils.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_point
     * @return
     */
    Vector2 worldUnitToPixel(const Point &p_point)
    {
        return {
            p_point.getX() * k_scale,
            p_point.getY() * k_scale
        };
    }

    /**
     * @brief Une description trop cool.
     * @param wx
     * @param wy
     * @return
     */
    Vector2 worldUnitToPixel(const float wx, const float wy)
    {
        return {
            wx * k_scale,
            wy * k_scale
        };
    }

    /**
     * @brief Une description trop cool.
     * @param p_point
     * @return
     */
    Vector2 pixelToWorldUnit(const Point &p_point)
    {
        return {
            p_point.getX() / k_scale,
            p_point.getY() / k_scale
        };
    }

    /**
     * @brief Une description trop cool.
     * @param sx
     * @param sy
     * @return
     */
    Vector2 pixelToWorldUnit(const float sx, const float sy)
    {
        return {
            sx / k_scale,
            sy / k_scale
        };
    }

    /**
     * @brief Une description trop cool.
     * @param p_segment
     * @param p_circle
     * @return
     */
    std::optional<std::pair<float, float> > intersect(
        const std::pair<Point, Point> &p_segment,
        const std::pair<Point, float> &p_circle
    )
    {
        const auto &[p1, p2] = p_segment;
        const auto &[c, r] = p_circle;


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

        return std::pair{std::max(0.f, tLo), std::min(tHi, 1.f)};
    }

    /**
     * @brief Une description trop cool.
     * @param p_zones
     * @return
     */
    std::vector<std::pair<float, float> > mergeIntervals(std::vector<std::pair<float, float> > p_zones)
    {
        if (p_zones.empty()) return {};

        // Sort intervals by starting boundary (tLo)
        std::ranges::sort(p_zones, [](const auto &a, const auto &b) { return a.first < b.first; });

        std::vector<std::pair<float, float> > merged;
        merged.push_back(p_zones.front());

        for (size_t i = 1; i < p_zones.size(); ++i)
        {
            auto &[fst, snd] = merged.back();

            if (const auto &current = p_zones[i]; current.first <= snd) // Overlaps or touches
                snd = std::max(snd, current.second);
            else
                merged.push_back(current);
        }

        return merged;
    }

    /**
     * @brief Une description trop cool.
     * @param p_delta
     * @param p_grabRadius
     * @return
     */
    bool isCollision(const Point &p_delta, const float p_grabRadius)
    {
        return std::hypot(p_delta.getX(), p_delta.getY()) <= p_grabRadius;
    }
}
