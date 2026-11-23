/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/Human.h"

#include "domain/IEntityEditorVisitor.h"
#include "domain/IEntityReadOnlyVisitor.h"
#include "domain/Utils.h"

namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_x
     * @param p_y
     */
    Human::Human(const float p_x, const float p_y) : Entity(p_x, p_y) {}

    /**
     * @brief Une description trop cool.
     * @param p_point
     */
    Human::Human(const Point &p_point) : Entity(p_point) {}

    /**
     * @brief Une description trop cool.
     * @return
     */
    const float &Human::getSpeed()
    {
        return s_speed;
    }

    /**
     * @brief Une description trop cool.
     * @param p_speed
     */
    void Human::setSpeed(const float p_speed)
    {
        s_speed = p_speed;
    }

    /**
     * @brief Une description trop cool.
     * @param p_visitor
     */
    void Human::accept(const IEntityReadOnlyVisitor &p_visitor) const
    {
        p_visitor.visit(*this);
    }

    /**
     * @brief Une description trop cool.
     * @param p_visitor
     */
    void Human::accept(IEntityEditorVisitor &p_visitor)
    {
        p_visitor.visit(*this);
    }
}
