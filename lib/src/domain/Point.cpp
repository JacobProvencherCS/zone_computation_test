/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#include "domain/Point.h"

namespace Collarobotion
{
    /**
     * @brief une description trop cool.
     */
    Point::Point() = default;

    /**
     * @brief Une description trop cool.
     * @param p_x
     * @param p_y
     */
    Point::Point(const float p_x, const float p_y) : m_x(p_x), m_y(p_y) {}

    /**
     * @brief Une description trop cool.
     */
    Point::operator Vector2() const
    {
        return {m_x, m_y};
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    const float &Point::getX() const
    {
        return m_x;
    }

    /**
     * @brief Une description trop cool.
     * @return
     */
    const float &Point::getY() const
    {
        return m_y;
    }

    /**
     * @brief Une description trop cool.
     * @param p_x
     */
    void Point::setX(const float p_x)
    {
        m_x = p_x;
    }

    /**
     * @brief Une description trop cool.
     * @param p_y
     */
    void Point::setY(const float p_y)
    {
        m_y = p_y;
    }

    /**
     * @brief Une description trop cool.
     * @param p_rhs
     * @return
     */
    Point &Point::operator+=(const Point &p_rhs)
    {
        m_x += p_rhs.m_x;
        m_y += p_rhs.m_y;
        return *this;
    }

    /**
     * @brief Une description trop cool.
     * @param p_rhs
     * @return
     */
    Point &Point::operator-=(const Point &p_rhs)
    {
        m_x -= p_rhs.m_x;
        m_y -= p_rhs.m_y;
        return *this;
    }

    /**
     * @brief Une description trop cool.
     * @param p_lhs
     * @param p_rhs
     * @return
     */
    Point operator+(Point p_lhs, const Point &p_rhs)
    {
        p_lhs += p_rhs;
        return p_lhs;
    }

    /**
     * @brief Une description trop cool.
     * @param p_lhs
     * @param p_rhs
     * @return
     */
    Point operator-(Point p_lhs, const Point &p_rhs)
    {
        p_lhs -= p_rhs;
        return p_lhs;
    }
}
