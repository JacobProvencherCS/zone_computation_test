/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_IENTITYREADONLY_H
#define ZONE_COMPUTATION_TEST_IENTITYREADONLY_H


#include "Point.h"

namespace Collarobotion
{
    class IEntityReadOnlyVisitor;

    /**
     * @class IEntityReadOnly
     * @brief classe representant un objet Entity mais pour lequel seul les valeurs peuvent etre lues en lecture seul.
     */
    class IEntityReadOnly
    {
    public:
        virtual ~IEntityReadOnly() = default;
        virtual void accept(const IEntityReadOnlyVisitor &p_visitor) const = 0;
        [[nodiscard]] virtual const Point &getPosition() const = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IENTITYREADONLY_H
