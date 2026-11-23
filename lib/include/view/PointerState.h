/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_POINTERSTATE_H
#define ZONE_COMPUTATION_TEST_POINTERSTATE_H

#include <cstdint>
#include "domain/Point.h"

namespace Collarobotion
{
    /**
     * @struct PointerState
     * @brief Une description trop cool.
     * @todo Should disappear when I'll use Qt :)
     */
    struct PointerState
    {
        Point position;
        bool justPressed = false;
        bool isDown = false;
    };
}


#endif //ZONE_COMPUTATION_TEST_POINTERSTATE_H
