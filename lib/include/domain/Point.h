/**
* @file Application.h
 * @date 2026-11-21
 * @author jacpr
 * @brief
 */

#ifndef ZONE_COMPUTATION_TEST_POINT_H
#define ZONE_COMPUTATION_TEST_POINT_H

#include <raylib.h>


namespace Collarobotion
{
    /**
     * @class Point
     * @brief Simple classe representent un point dans l'espace
     */
    class Point
    {
    public:
        Point();
        Point(float p_x, float p_y);

        [[nodiscard]] explicit operator Vector2() const;

        [[nodiscard]] const float &getX() const;
        [[nodiscard]] const float &getY() const;

        void setX(float p_x);
        void setY(float p_y);

        Point &operator+=(const Point &p_rhs);
        Point &operator-=(const Point &p_rhs);

        friend Point operator+(Point p_lhs, const Point &p_rhs);
        friend Point operator-(Point p_lhs, const Point &p_rhs);

    private:
        float m_x{};
        float m_y{};
    };
}

#endif //ZONE_COMPUTATION_TEST_POINT_H
