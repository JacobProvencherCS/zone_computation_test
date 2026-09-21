#ifndef ZONE_COMPUTATION_TEST_RAIL_H
#define ZONE_COMPUTATION_TEST_RAIL_H

#include "Point.h"
#include "Robot.h"
#include <memory>

struct Rail
{
    Point p1;
    Point p2;
    std::unique_ptr<Robot> robot;
};

#endif //ZONE_COMPUTATION_TEST_RAIL_H
