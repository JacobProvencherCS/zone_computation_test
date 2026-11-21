#include "domain/Entity.h"


namespace Collarobotion
{
    Entity::Entity(const Point &p_point) : m_position(p_point) {}
    Entity::Entity(const float x, const float y) : m_position(x, y) {}

    const Point &Entity::getPosition() const
    {
        return m_position;
    }

    void Entity::setPosition(const Point &p_point)
    {
        // TODO: construction par assignation dans la classe Point (pour pouvoir call: m_position = p_point)
        setX(p_point.getX());
        setY(p_point.getY());
    }

    void Entity::setPosition(const float p_x, const float p_y)
    {
        setX(p_x);
        setY(p_y);
    }

    void Entity::setX(const float p_x)
    {
        m_position.setX(p_x);
    }

    void Entity::setY(const float p_y)
    {
        m_position.setY(p_y);
    }
}
