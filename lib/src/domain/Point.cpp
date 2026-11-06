#include "domain/Point.h"

namespace Collarobotion
{
    Point::Point() = default;

    Point::Point(const float p_x, const float p_y) : m_x(p_x), m_y(p_y) {}

    Point::operator Vector2() const
    {
        return {m_x, m_y};
    }

    const float &Point::getX() const
    {
        return m_x;
    }

    const float &Point::getY() const
    {
        return m_y;
    }

    void Point::setX(const float p_x)
    {
        m_x = p_x;
    }

    void Point::setY(const float p_y)
    {
        m_y = p_y;
    }

    Point &Point::operator+=(const Point &p_rhs)
    {
        m_x += p_rhs.m_x;
        m_y += p_rhs.m_y;
        return *this;
    }

    Point &Point::operator-=(const Point &p_rhs)
    {
        m_x -= p_rhs.m_x;
        m_y -= p_rhs.m_y;
        return *this;
    }

    Point operator+(Point p_lhs, const Point &p_rhs)
    {
        p_lhs += p_rhs;
        return p_lhs;
    }

    Point operator-(Point p_lhs, const Point &p_rhs)
    {
        p_lhs -= p_rhs;
        return p_lhs;
    }
}
