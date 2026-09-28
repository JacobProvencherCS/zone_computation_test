#include <cmath>
#include <iostream>
#include <raylib.h>
#include <vector>
#include <memory>
#include <Eigen/Dense>


int main()
{
    std::vector<std::pair<Vector2, Vector2> > intervals = {
        {Vector2(1, 2), Vector2(3, 4)},
        {Vector2(2, 3), Vector2(4, 5)}
    };
    const auto [x, y] = intervals[0].first;
    const float dx = intervals[1].first.x - intervals[0].first.x;
    const float dy = intervals[1].first.y - intervals[0].first.y;
    const float theta = std::atan(dy / dx);
    std::cout << theta << std::endl;


    for (auto &[start, end]: intervals)
    {
        start.x -= x;
        start.y -= y;
        end.x -= x;
        end.y -= y;
    }

    for (auto &[start, end]: intervals)
    {
        std::cout << start.x << start.y << end.x << end.y << std::endl;
    }

    const Eigen::MatrixXd a{
        {std::cos(theta), std::sin(theta)},
        {-std::sin(theta), std::cos(theta)}
    };

    std::cout << a << std::endl;
    std::cout << std::endl;
    std::cout << a.transpose() << std::endl;


    return 0;
}
