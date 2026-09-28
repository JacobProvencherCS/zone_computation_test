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
    const float theta = std::atan(dy/dx);


    for (auto &[start, end]: intervals)
    {
        start.x -= x;
        start.y -= y;
        end.x -= x;
        end.y -= y;
    }

    const Eigen::Vector2d v(2.0, 5.0);

    std::cout << v << std::endl;


    return 0;
}
