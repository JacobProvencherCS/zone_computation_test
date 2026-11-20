#ifndef ZONE_COMPUTATION_TEST_IENTITYREADONLY_H
#define ZONE_COMPUTATION_TEST_IENTITYREADONLY_H


#include "Point.h"

namespace Collarobotion
{
    class IEntityEditorVisitor;
    class IEntityReadOnlyVisitor;

    /**
     * @class IEntityReadOnly
     * @brief classe representant un objet Entity mais pour lequel seul les valeurs peuvent etre lues en lecture seul.
     */
    class IEntityReadOnly
    // TODO: I'm thinking that this should be named "IEntity" (not IEntityReadOnly... )
    // TODO: nevermind that, but actually, IEntityReadOnly and IEntity both deserve there place I think...
    {
    public:
        virtual ~IEntityReadOnly() = default;
        virtual void accept(const IEntityReadOnlyVisitor &p_visitor) const = 0;
        virtual void accept(IEntityEditorVisitor &p_visitor) = 0;
        [[nodiscard]] virtual const Point &getPosition() const = 0;
    };
}


#endif //ZONE_COMPUTATION_TEST_IENTITYREADONLY_H
