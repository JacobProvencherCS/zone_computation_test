/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/Entity.h"


namespace Collarobotion
{
    /**
     * @brief Une description trop cool.
     * @param p_point
     */
    Entity::Entity(const Point &p_point) : m_position(p_point) {}

    /**
     * @brief Une description trop cool.
     * @param x
     * @param y
     */
    Entity::Entity(const float x, const float y) : m_position(x, y) {}

    /**
     * @brief Une description trop cool.
     * @return
     */
    const Point &Entity::getPosition() const
    {
        return m_position;
    }

    /**
     * @brief Une description trop cool.
     * @todo Construction par assignation dans la classe Point (pour pouvoir call: m_position = p_point)
     * @param p_point
     */
    void Entity::setPosition(const Point &p_point)
    {
        setX(p_point.getX());
        setY(p_point.getY());
    }

    /**
     * @brief Une description trop cool.
     * @param p_x
     * @param p_y
     */
    void Entity::setPosition(const float p_x, const float p_y)
    {
        setX(p_x);
        setY(p_y);
    }

    /**
     * @brief Une description trop cool.
     * @param p_x
     */
    void Entity::setX(const float p_x)
    {
        m_position.setX(p_x);
    }

    /**
     * @brief Une description trop cool.
     * @param p_y
     */
    void Entity::setY(const float p_y)
    {
        m_position.setY(p_y);
    }
}
