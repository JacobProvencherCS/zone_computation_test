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
        return m_speed;
    }

    void Human::setSpeed(const float p_speed)
    {
        m_speed = p_speed;
    }

<<<<<<< HEAD

    // TODO: contains some `view` code... fix that
    void Human::update(const PointerState &p_pointer)
    {
        if (const Point currentPosition = getPosition();
            p_pointer.justPressed && isCollision(currentPosition - p_pointer.position, k_grabRadius))
=======
    void Human::update(const PointerState &p_pointer)
    {
        const Point currentPosition = getPosition();

        if (p_pointer.justPressed && isCollision(currentPosition - p_pointer.position, k_grabRadius))
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern)
        {
            m_isDragging = true;
            m_offset = currentPosition - p_pointer.position;
        }

        if (!p_pointer.isDown)
            m_isDragging = false;

        if (m_isDragging)
            setPosition(p_pointer.position + m_offset);
    }

    void Human::accept(const IEntityReadOnlyVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }
<<<<<<< HEAD

    void Human::accept(IEntityEditorVisitor &p_visitor)
    {
        p_visitor.visit(*this);
    }
=======
>>>>>>> ca7e0a5 (Reussir a faire fonctionner le programme avec le Visitor Pattern)
}
