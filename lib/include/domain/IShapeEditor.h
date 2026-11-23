/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_ISHAPEEDITOR_H
#define ZONE_COMPUTATION_TEST_ISHAPEEDITOR_H

#include "domain/Point.h"

namespace Collarobotion
{
    /**
     * @class IShapeEditor
     * @brief Une description trop cool.
     */
    class IShapeEditor
    {
    public:
        virtual ~IShapeEditor() = default;
        virtual bool tryGrabShape(const Point &p_pointer) = 0;
        virtual void grab(const Point &p_pointer) = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_ISHAPEEDITOR_H
