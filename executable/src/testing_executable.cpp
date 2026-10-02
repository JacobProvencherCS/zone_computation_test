#include <cmath>
#include <iostream>
#include <raylib.h>
#include <vector>
#include <memory>
#include <Eigen/Dense>
#include <algorithm>


using Interval = std::pair<float, float>;

std::vector<Interval> merge1dIntervals(std::vector<Interval> p_intervals);
std::vector<std::pair<Vector2, Vector2> > merge2dIntervals(std::vector<std::pair<Vector2, Vector2> > &p_intervals);

int main()
{
    std::vector<std::pair<Vector2, Vector2> > interval1 = {
        {Vector2(5, 6), Vector2(6, 7)},
        {Vector2(0, 1), Vector2(1, 2)},
        {Vector2(0.5f, 1.5f), Vector2(2, 3)}
    };

    std::vector<std::pair<Vector2, Vector2> > interval2 = {
        {Vector2(0, 0), Vector2(2, 4)},
        {Vector2(1, 2), Vector2(3, 6)},
        {Vector2(2.5f, 5), Vector2(4, 8)}
    };

    std::vector<std::pair<Vector2, Vector2> > interval3 = {
        {Vector2(0, 3), Vector2(2, 3)},
        {Vector2(1, 3), Vector2(4, 3)},
        {Vector2(-1, 3), Vector2(0.5f, 3)}
    };

    std::vector<std::pair<Vector2, Vector2> > interval4 = {
        {Vector2(3, 3), Vector2(0, 0)},
        {Vector2(2, 2), Vector2(5, 5)}
    };

    std::vector<std::pair<Vector2, Vector2> > interval5 = {
        {Vector2(4, 4), Vector2(8, 8)},
        {Vector2(0, 0), Vector2(4, 4)},  // touche le précédent en un seul point (4,4)
        {Vector2(2, 2), Vector2(3, 3)},  // entièrement contenu dans le 2e
        {Vector2(7, 7), Vector2(10, 10)} // chevauche le 1er
    };

    for (auto interval: {interval1, interval2, interval3, interval4, interval5})
    {
        merge2dIntervals(interval);

        std::cout << "==================================" << std::endl;
        for (auto &[start, end]: interval)
        {
            std::cout << "(" << start.x << "," << start.y << ")" << "-" << "(" << end.x << "," << end.y << ")" <<
                    std::endl;
        }
        std::cout << std::endl;
    }

    return 0;
}

std::vector<Interval> merge1dIntervals(std::vector<Interval> p_intervals)
{
    if (p_intervals.empty()) return {};

    std::ranges::sort(p_intervals.begin(), p_intervals.end());

    std::vector<Interval> result;
    result.push_back(p_intervals.front());

    for (std::size_t i = 1; i < p_intervals.size(); ++i)
    {
        auto &[fst, snd] = result.back();

        if (const auto &current = p_intervals[i]; current.first <= snd) // overlaps or touches
            snd = std::max(snd, current.second);
        else
            result.push_back(current); // is a separate interval
    }

    return result;
}

std::vector<std::pair<Vector2, Vector2> > merge2dIntervals(std::vector<std::pair<Vector2, Vector2> > &p_intervals)
{
    auto lexLess = [](const Vector2 &a, const Vector2 &b)
    {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    };

    // Normalize so start <= end
    for (auto &[start, end]: p_intervals)
        if (lexLess(end, start)) std::swap(start, end);

    for (auto &[start, end]: p_intervals)
    {
        std::cout << "(" << start.x << "," << start.y << ")" << "-" << "(" << end.x << "," << end.y << ")" << std::endl;
    }

    const auto [x, y] = p_intervals[0].first;
    const float theta = std::atan2(p_intervals[0].second.y - y,
                                   p_intervals[0].second.x - x);
    const Eigen::Matrix2d rot{
        {std::cos(theta), std::sin(theta)},
        {-std::sin(theta), std::cos(theta)}
    };

    for (auto &[start, end]: p_intervals)
    {
        start.x -= x;
        start.y -= y;
        end.x -= x;
        end.y -= y;
    }

    std::vector<std::pair<Eigen::Vector2d, Eigen::Vector2d> > eigenIntervals;
    eigenIntervals.reserve(p_intervals.size());

    std::ranges::transform(
        p_intervals,
        std::back_inserter(eigenIntervals),
        [](const std::pair<Vector2, Vector2> &interval)
        {
            return std::make_pair(
                Eigen::Vector2d(interval.first.x, interval.first.y),
                Eigen::Vector2d(interval.second.x, interval.second.y)
            );
        }
    );

    for (auto &[start, end]: eigenIntervals)
    {
        start = rot * start;
        end = rot * end;
    }

    std::vector<std::pair<float, float> > intervals_1d;
    intervals_1d.reserve(eigenIntervals.size());

    std::ranges::transform(
        eigenIntervals,
        std::back_inserter(intervals_1d),
        [](const std::pair<Eigen::Vector2d, Eigen::Vector2d> &eigenInterval)
        {
            return std::make_pair(
                eigenInterval.first.x(),
                eigenInterval.second.x()
            );
        }
    );

    intervals_1d = merge1dIntervals(intervals_1d);

    eigenIntervals.clear();
    std::ranges::transform(
        intervals_1d,
        std::back_inserter(eigenIntervals),
        [](const std::pair<float, float> &interval_1d)
        {
            return std::make_pair(
                Eigen::Vector2d(interval_1d.first, 0),
                Eigen::Vector2d(interval_1d.second, 0)
            );
        }
    );

    for (auto &[start, end]: eigenIntervals)
    {
        start = rot.transpose() * start;
        end = rot.transpose() * end;
    }

    p_intervals.clear();
    std::ranges::transform(
        eigenIntervals,
        std::back_inserter(p_intervals),
        [](const std::pair<Eigen::Vector2d, Eigen::Vector2d> &eigenInterval)
        {
            return std::make_pair(
                Vector2(eigenInterval.first.x(), eigenInterval.first.y()),
                Vector2(eigenInterval.second.x(), eigenInterval.second.y())
            );
        }
    );

    for (auto &[start, end]: p_intervals)
    {
        start.x += x;
        start.y += y;
        end.x += x;
        end.y += y;
    }

    return p_intervals;
}
