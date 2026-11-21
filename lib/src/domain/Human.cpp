#include "domain/Human.h"

#include "domain/IEntityEditorVisitor.h"
#include "domain/IEntityReadOnlyVisitor.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    Human::Human(const float p_x, const float p_y) : Entity(p_x, p_y) {}
    Human::Human(const Point &p_point) : Entity(p_point) {}

    const float &Human::getSpeed()
    {
        return s_speed;
    }

    void Human::setSpeed(const float p_speed)
    {
        s_speed = p_speed;
    }

    void Human::accept(const IEntityReadOnlyVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }

    void Human::accept(IEntityEditorVisitor &p_visitor)
    {
        p_visitor.visit(*this);
    }
}
