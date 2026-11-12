#ifndef ZONE_COMPUTATION_TEST_POINTERSTATE_H
#define ZONE_COMPUTATION_TEST_POINTERSTATE_H

#include <cstdint>
#include "domain/Point.h"

namespace Collarobotion
{
    struct PointerState
    {
        Point position;
        bool justPressed = false;
        bool isDown = false;
        std::uint32_t entityId = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_POINTERSTATE_H
