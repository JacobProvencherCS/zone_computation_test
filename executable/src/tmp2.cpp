#include <cmath>
#include <iostream>
#include <raylib.h>
#include <vector>
#include <memory>
#include <Eigen/Dense>
#include <algorithm>


std::vector<std::vector<float> > merge1dIntervals(std::vector<std::vector<float> > p_intervals);
std::vector<std::vector<Vector2> > merge2dIntervals(std::vector<std::vector<Vector2> > &p_intervals);

int main()
{
    std::vector<std::vector<Vector2> > interval1 = {
        {Vector2(5, 6), Vector2(6, 7)},
        {Vector2(0, 1), Vector2(1, 2)},
        {Vector2(0.5f, 1.5f), Vector2(2, 3)}
    };

    std::vector<std::vector<Vector2> > interval2 = {
        {Vector2(0, 0), Vector2(2, 4)},
        {Vector2(1, 2), Vector2(3, 6)},
        {Vector2(2.5f, 5), Vector2(4, 8)}
    };

    std::vector<std::vector<Vector2> > interval3 = {
        {Vector2(0, 3), Vector2(2, 3)},
        {Vector2(1, 3), Vector2(4, 3)},
        {Vector2(-1, 3), Vector2(0.5f, 3)}
    };

    std::vector<std::vector<Vector2> > interval4 = {
        {Vector2(3, 3), Vector2(0, 0)},
        {Vector2(2, 2), Vector2(5, 5)}
    };

    std::vector<std::vector<Vector2> > interval5 = {
        {Vector2(4, 4), Vector2(8, 8)},
        {Vector2(0, 0), Vector2(4, 4)},  // touche le précédent en un seul point (4,4)
        {Vector2(2, 2), Vector2(3, 3)},  // entièrement contenu dans le 2e
        {Vector2(7, 7), Vector2(10, 10)} // chevauche le 1er
    };

    for (auto interval: {interval1, interval2, interval3, interval4, interval5})
    {
        for (auto &p: interval)
        {
            std::cout << "(" << p.front().x << "," << p.front().y << ")" << "-" << "(" << p.back().x <<
                    "," << p.back().y << ")" << std::endl;
        }

        merge2dIntervals(interval);
        std::cout << "==================================" << std::endl;

        for (auto &p: interval)
        {
            std::cout << "(" << p.front().x << "," << p.front().y << ")" << "-" << "(" << p.back().x << "," << p.back().
                    y << ")" <<
                    std::endl;
        }
        std::cout << std::endl;
    }

    return 0;
}

std::vector<std::vector<float> > merge1dIntervals(std::vector<std::vector<float> > p_intervals)
{
    // front()/back() on an empty vector is UB, so drop malformed intervals
    std::erase_if(p_intervals, [](const Interval &interval) { return interval.size() < 2; });

    if (p_intervals.empty()) return {};

    std::ranges::sort(p_intervals); // lexicographic: by start, then by end

    std::vector<Interval> result;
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

std::vector<std::vector<Vector2> > merge2dIntervals(std::vector<std::vector<Vector2> > &p_intervals)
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
