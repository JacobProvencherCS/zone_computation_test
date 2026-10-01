#include <cmath>
#include <iostream>
#include <raylib.h>
#include <vector>
#include <memory>
#include <Eigen/Dense>
#include <algorithm>


using Interval = std::pair<float, float>;

std::vector<Interval> mergeIntervals(std::vector<Interval> intervals);

int main()
{

    // std::vector<std::pair<Vector2, Vector2> > intervals = {
    //     {Vector2(5, 6), Vector2(6, 7)},
    //     {Vector2(0, 1), Vector2(1, 2)},
    //     {Vector2(0.5f, 1.5f), Vector2(2, 3)}
    // };

    // std::vector<std::pair<Vector2, Vector2>> intervals = {
    //     {Vector2(0, 0),     Vector2(2, 4)},
    //     {Vector2(1, 2),     Vector2(3, 6)},
    //     {Vector2(2.5f, 5),  Vector2(4, 8)}
    // };

    // std::vector<std::pair<Vector2, Vector2>> intervals = {
    //     {Vector2(4, 4), Vector2(8, 8)},
    //     {Vector2(0, 0), Vector2(4, 4)},   // touche le précédent en un seul point (4,4)
    //     {Vector2(2, 2), Vector2(3, 3)},   // entièrement contenu dans le 2e
    //     {Vector2(7, 7), Vector2(10, 10)}  // chevauche le 1er
    // };

    // std::vector<std::pair<Vector2, Vector2>> intervals = {
    //     {Vector2(0, 3),    Vector2(2, 3)},
    //     {Vector2(1, 3),    Vector2(4, 3)},
    //     {Vector2(-1, 3),   Vector2(0.5f, 3)}
    // };

    std::vector<std::pair<Vector2, Vector2>> intervals = {
        {Vector2(3, 3), Vector2(0, 0)},
        {Vector2(2, 2), Vector2(5, 5)}
    };

    auto lexLess = [](const Vector2 &a, const Vector2 &b)
    {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    };

    for (auto &[start, end] : intervals)
        if (lexLess(end, start)) std::swap(start, end);

    for (auto &[start, end]: intervals)
    {
        std::cout << "(" << start.x << "," << start.y << ")" << "-" << "(" << end.x << "," << end.y << ")" << std::endl;
    }
    // std::cout << "==================================" << std::endl;

    const auto [x, y] = intervals[0].first;
    const float theta = std::atan2(intervals[0].second.y - y,
                                   intervals[0].second.x - x);
    const Eigen::Matrix2d rot{
        {std::cos(theta), std::sin(theta)},
        {-std::sin(theta), std::cos(theta)}
    };

    for (auto &[start, end]: intervals)
    {
        start.x -= x;
        start.y -= y;
        end.x -= x;
        end.y -= y;
    }

    std::vector<std::pair<Eigen::Vector2d, Eigen::Vector2d> > eigenIntervals;
    eigenIntervals.reserve(intervals.size());

    std::ranges::transform(
        intervals,
        std::back_inserter(eigenIntervals),
        [](const std::pair<Vector2, Vector2> &interval)
        {
            return std::make_pair(
                Eigen::Vector2d(interval.first.x, interval.first.y),
                Eigen::Vector2d(interval.second.x, interval.second.y)
            );
        }
    );

    // std::cout << std::endl;
    // for (auto &[start, end]: eigenIntervals)
    // {
    //     std::cout << "(" << start.x() << "," << start.y() << ")" << "-"  << "(" << end.x() << "," << end.y() << ")" << std::endl;
    // }

    for (auto &[start, end]: eigenIntervals)
    {
        start = rot * start;
        end = rot * end;
    }

    // std::cout << std::endl;
    // for (auto &[start, end]: eigenIntervals)
    // {
    //     std::cout << "(" << start.x() << ", " << start.y() << ")" << std::endl;
    //     std::cout << "(" << end.x() << ", " << end.y() << ")" << std::endl;
    // }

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

    // std::cout << std::endl;
    // for (auto &[first, second]: intervals_1d)
    // {
    //     std::cout << first << " " << second << std::endl;
    // }

    intervals_1d = mergeIntervals(intervals_1d);

    // std::cout << std::endl;
    // for (auto &[first, second]: intervals_1d)
    // {
    //     std::cout << first << " " << second << std::endl;
    // }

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

    // std::cout << std::endl;
    // for (auto &[start, end]: eigenIntervals)
    // {
    //     std::cout << "(" << start.x() << ", " << start.y() << ")" << std::endl;
    //     std::cout << "(" << end.x() << ", " << end.y() << ")" << std::endl;
    // }

    for (auto &[start, end]: eigenIntervals)
    {
        start = rot.transpose() * start;
        end = rot.transpose() * end;
    }

    intervals.clear();
    std::ranges::transform(
        eigenIntervals,
        std::back_inserter(intervals),
        [](const std::pair<Eigen::Vector2d, Eigen::Vector2d> &eigenInterval)
        {
            return std::make_pair(
                Vector2(eigenInterval.first.x(), eigenInterval.first.y()),
                Vector2(eigenInterval.second.x(), eigenInterval.second.y())
            );
        }
    );

    // std::cout << std::endl;
    // for (auto &[start, end]: intervals)
    // {
    //     std::cout << "(" << start.x << ", " << start.y << ")" << std::endl;
    //     std::cout << "(" << end.x << ", " << end.y << ")" << std::endl;
    // }

    for (auto &[start, end]: intervals)
    {
        start.x += x;
        start.y += y;
        end.x += x;
        end.y += y;
    }

    std::cout << "==================================" << std::endl;
    for (auto &[start, end]: intervals)
    {
        std::cout << "(" << start.x << "," << start.y << ")" << "-" << "(" << end.x << "," << end.y << ")" << std::endl;
    }

    return 0;
}

std::vector<Interval> mergeIntervals(std::vector<Interval> intervals)
{
    if (intervals.empty()) return {};

    std::ranges::sort(intervals.begin(), intervals.end());

    std::vector<Interval> result;
    result.push_back(intervals.front());

    for (std::size_t i = 1; i < intervals.size(); ++i)
    {
        auto &[fst, snd] = result.back();

        if (const auto &current = intervals[i]; current.first <= snd) // overlaps or touches
            snd = std::max(snd, current.second);
        else
            result.push_back(current); // is a separate interval
    }

    return result;
}
